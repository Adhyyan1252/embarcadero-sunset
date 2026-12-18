"""Sample-accurate propagation for the waterfront walk, in metres and seconds."""
from functools import lru_cache
from pathlib import Path

import numpy as np
import pandas as pd
from scipy import signal

ROOT = Path(__file__).resolve().parent
RATE = 48000
# Listener and source positions are exported in seconds from the start
# of the finished shot. The last two seconds are a pad for propagation.
FIRST = 0
DURATION = 58
END = FIRST + DURATION
COUNT = RATE * DURATION
TAU = 2 * np.pi
SPEED = 343.0


def timebase(seconds):
    return np.arange(round(seconds * RATE)) / RATE


def db(level):
    return np.power(10.0, level / 20)


def ease(t, begin, end):
    u = np.clip((t - begin) / (end - begin), 0, 1)
    return u * u * (3 - 2 * u)


def edges(t, attack=.012, release=.025):
    return ease(t, 0, attack) * ease(t, t[-1], t[-1] - release)


def rms(x):
    return np.sqrt(np.mean(np.square(x)))


def normalized(x):
    return x / max(rms(x), 1e-10)


@lru_cache(maxsize=128)
def coefficients(low, high, order):
    if not low:
        return signal.butter(order, high, fs=RATE, output="sos")
    if not high:
        return signal.butter(order, low, "highpass", fs=RATE, output="sos")
    return signal.butter(order, [low, high], "bandpass", fs=RATE, output="sos")


def filtered(x, low, high, order=2):
    return signal.sosfilt(coefficients(low, high, order), x, axis=0)


def noise(t, rng, low, high, order=2):
    raw = rng.standard_normal(len(t) + 640)
    return normalized(filtered(raw, low, high, order)[640:])


def drift(t, rng, hz):
    """Low-rate irregular amplitude and pitch movement without a looping cycle."""
    s = t * hz
    knots = rng.standard_normal(int(s.max()) + 3)
    i = s.astype(int)
    u = s - i
    return knots[i] + (knots[i + 1] - knots[i]) * (u * u * (3 - 2 * u))


def phase(frequency):
    return np.cumsum(frequency) * (TAU / RATE)


def sum_at(bus, offset, wave, scale=1.0):
    start = max(0, offset)
    stop = min(len(bus), offset + len(wave))
    if stop > start:
        bus[start:stop] += scale * wave[start-offset:stop-offset]


def read_track(name):
    return pd.read_csv(ROOT / (name + ".csv"))


def passes(data):
    """Split a return visit into its own audible pass, never spanning an off-camera gap."""
    for number, frames in data.groupby('id'):
        for _, part in frames.groupby((frames.t.diff() > .11).cumsum()):
            if len(part) >= 2:
                yield number, part


def rail_visits():
    """Select the train runs that actually stop during playback."""
    for _, run in read_track("rails").groupby("run"):
        stop = run.loc[run.speed < .001, "t"]
        if stop.empty:
            continue
        yield run[(run.t >= stop.iloc[0] - 23) & (run.t <= stop.iloc[-1] + 32)]


class Listener:
    def __init__(self):
        view = read_track("listener")
        self.time = view.t.to_numpy()
        assert abs(self.time[-1] - END - 2) < 1/60, "Rebuild the listener paths for this route"
        self.scene = view.scene.to_numpy()
        assert np.all(np.diff(self.scene) >= 0)
        self.cycle = view.cycle.to_numpy()
        self.position = view[["x", "y", "z"]].to_numpy()
        self.right = view[["rx", "ry"]].to_numpy()
        self.forward = view[["fx", "fy"]].to_numpy()
        cuts = self.time[1:][np.diff(view.shot) != 0].round(3)
        cuts = cuts[(cuts > FIRST) & (cuts < END)]
        self.shots = list(zip([FIRST, *cuts], [*cuts, END]))

    def scene_at(self, elapsed):
        """Look up the camera's position on the original route clock."""
        return np.interp(elapsed, self.time, self.scene)

    def elapsed_at(self, scene):
        """Schedule a landmark cue while retaining its natural duration."""
        return np.interp(scene, self.scene, self.time)

    def relative(self, t, x, y, z):
        dx = x - np.interp(t, self.time, self.position[:, 0])
        dy = y - np.interp(t, self.time, self.position[:, 1])
        dz = z - np.interp(t, self.time, self.position[:, 2])
        dist = np.sqrt(dx * dx + dy * dy + dz * dz)
        def dot(axis):
            return (dx * np.interp(t, self.time, axis[:, 0]) +
                    dy * np.interp(t, self.time, axis[:, 1])) / np.maximum(dist, .25)
        return dist, dot(self.right), dot(self.forward)


listener = Listener()


class Track:
    def __init__(self, seed):
        self.rng = np.random.default_rng(seed)
        self.stereo = np.zeros((COUNT, 2))

    def spot(self, wave, start, pan, level, reflection=0.0):
        """Short local detail. Low frequencies diffract around the listener."""
        start -= FIRST
        if start > DURATION or start + len(wave)/RATE + .05 < 0:
            return
        pan = np.clip(pan, -.99, .99)
        bass = filtered(wave, 0, 1420)
        gain = db(level)
        for ch, sign in enumerate((-1, 1)):
            side = sign * pan
            light = np.sqrt(1 + .68 * side)
            ear = wave + (.29 * max(0, -side)) * (bass - wave)
            delay = round(RATE * (start - side * .000305))
            sum_at(self.stereo[:, ch], delay, ear, gain * light)
            if reflection:
                tap = delay + round((.0257 + .0035 * side + .0008 * sign) * RATE)
                sum_at(self.stereo[:, 1-ch], tap, bass, gain * reflection)

    def source(self, wave, start, x, y, z, level, reference=1.0, power=1.0):
        """Moving source with retarded time, including Doppler and head shadow.

        x, y, z are scalars or arrays at 120 Hz beginning at start. Amplitude
        is specified at reference metres. The distance law softens nearby.
        """
        if start > END + .06 or start + len(wave)/RATE < FIRST - 2.6:
            return
        stride = RATE // 120
        control = np.arange(0, len(wave), stride)
        times = start + control / RATE
        high = wave - filtered(wave, 0, 2200, 1)
        # Propagate separately into each shot. A single interpolation through
        # the cuts would move the listener across several blocks in one frame.
        for begin, end in listener.shots:
            if start > end + .06 or times[-1] < begin - 2.6:
                continue
            sl = slice(np.searchsorted(times, begin - 2.6), np.searchsorted(times, end + .08))
            if len(times[sl]) < 2:
                continue
            positions = [a if np.isscalar(a) else a[sl] for a in (x, y, z)]
            arrival = np.clip(times[sl], begin, end - 1/60)
            dist = listener.relative(arrival, *positions)[0]
            arrival = np.clip(times[sl] + dist / SPEED, begin, end - 1/60)
            dist, pan, ahead = listener.relative(arrival, *positions)
            self._arrive(wave, high, times[sl], control[sl], dist, pan, ahead,
                         level, reference, power, begin, end)

    def _arrive(self, wave, high, times, control, dist, pan, ahead,
                level, reference, power, begin, end):
        begin -= FIRST
        end -= FIRST
        times = times - FIRST
        gain = db(level) * (reference / np.hypot(.55 * reference, dist)) ** power
        gain *= 1 + .068 * ahead
        for ch, sign in enumerate((-1, 1)):
            side = sign * np.clip(pan, -1, 1)
            samples = (times + dist / SPEED - side * .00031) * RATE
            first = max(0, round((begin - .06) * RATE), int(samples[0]))
            last = min(COUNT, round((end + .06) * RATE), int(samples[-1]) + 1)
            if last <= first:
                continue
            amps = gain * np.sqrt(1 + .63 * side)
            air = np.exp(-dist * .00168)
            air *= 1 - .38 * np.maximum(-side, 0) - .175 * np.maximum(-ahead, 0)
            # Interpolate delay between control points, sample the emitted
            # pressure there, and only then apply distance and head shading.
            received = np.arange(first, last)
            loc = np.interp(received, samples, control)
            index = loc.astype(np.int32).clip(0, len(wave) - 2)
            frac = loc - index
            mono = (1 - frac) * wave[index] + frac * wave[index + 1]
            bright = (1 - frac) * high[index] + frac * high[index + 1]
            mono += bright * np.interp(loc, control, air - 1)
            if first < (begin+.06)*RATE:
                mono *= ease(received, (begin-.06)*RATE, (begin+.06)*RATE)
            if last > (end-.06)*RATE:
                mono *= ease(received, (end+.06)*RATE, (end-.06)*RATE)
            self.stereo[first:last, ch] += mono * np.interp(loc, control, amps)

    def save(self, name):
        assert np.isfinite(self.stereo).all()
        path = ROOT / "tracks"
        path.mkdir(exist_ok=True)
        np.save(path / name, self.stereo.astype(np.float32))
        levels = np.array([rms(x) for x in np.array_split(self.stereo, (DURATION + 4) // 5)])
        print(name, np.round(20 * np.log10(levels + 1e-8), 1), flush=True)
