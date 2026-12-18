"""Stereo master from deterministic, separately reproducible sound layers."""
import numpy as np
from scipy import signal, ndimage
from scipy.io import wavfile

from acoustics import (ROOT, RATE, COUNT, FIRST, DURATION, db, edges, ease, filtered, noise,
                       listener, rail_visits, timebase)


def echoes(mix, street):
    rng = np.random.default_rng(7488931)
    # Reflections rise alongside masonry pier sheds and storefronts.
    close = np.zeros_like(mix)
    short = timebase(.69)
    for ch in (0, 1):
        residual = noise(short, rng, 125, 4739) * np.exp(-10.2 * short)
        residual *= ease(short, .028, .107)
        residual *= .235 / np.linalg.norm(residual)
        residual[round((.0334 + .0017 * ch) * RATE)] += .204
        residual[round((.066 + .003 * ch) * RATE)] -= .136
        residual[round((.152 + .005 * ch) * RATE)] += .103
        reflected = signal.oaconvolve(filtered(mix[:, 1-ch], 108, 4260), residual)
        close[:, ch] = reflected[:COUNT] * (.327 + .61 * street)
    return close


def contour(samples, center, q, gain):
    """Broad parametric equalizer. Keep phase consistent across both ears."""
    amplitude = 10 ** (gain / 40)
    w = 2 * np.pi * center / RATE
    mid = -2 * np.cos(w)
    alpha = np.sin(w) / (2*q)
    b = [1 + alpha * amplitude, mid, 1 - alpha * amplitude]
    a = [1 + alpha / amplitude, mid, 1 - alpha / amplitude]
    return signal.lfilter(b, a, samples, axis=0)


def master():
    mix = np.zeros((COUNT, 2))
    levels = {"air": -20.4, "birds": -4.7, "water": -4.4, "ferry": -18.3, "stride": -2.8,
              "voices": -.8, "traffic": -6.2, "train": -2.8, "bikes": -4.45,
              "game": -13.3, "steps": -7.2, "applause": -12.4, "chant": -9.85,
              "tableware": -1.85}
    time = timebase(DURATION) + FIRST
    scene = listener.scene_at(time)
    # Train position, braking and doors use the exported playback clock.
    stops = []
    for run in rail_visits():
        if run.t.iloc[-1] < FIRST:
            continue
        dwell = run.loc[run.speed < .001, "t"]
        closing = run.loc[run.doors > .992, "t"].iloc[-1]
        stops.append((dwell.iloc[0], dwell.iloc[-1], closing))
    platform = np.zeros_like(time)
    approach = np.zeros_like(time)
    for arrival, departure, _ in stops:
        platform += ease(time, arrival - 2.5, arrival - .39) * ease(time, departure + 2.6, departure + .42)
        approach += ease(time, arrival - 1.74, arrival - .86) * ease(time, arrival + .23, arrival - .3)

    # Spatial envelopes follow the non-uniform camera path.
    def near(begin, enter, leave, end):
        return ease(scene, begin, enter) * ease(scene, end, leave)

    crossing = near(154.6, 161.8, 166, 170)
    portwalk = near(166, 173, 189, 194)
    park = near(108, 121, 146, 157)
    market = ease(scene, 323, 333)
    harbor = .65 * near(190, 196, 207, 212) + .61 * near(284, 295, 310, 319)
    patio = near(201, 204, 208, 213) + near(249, 253, 255, 258)
    storefronts = near(211, 214, 219, 222) + near(318, 322, 326, 329)
    street = .27 + .58 * portwalk + .39 * near(248, 259, 269, 276)
    street += .47 * market + .45 * storefronts
    for name, gain in levels.items():
        layer = np.load(ROOT / "tracks" / (name + ".npy"))
        assert layer.shape == mix.shape, f"Regenerate {name} for {DURATION} seconds"
        if name in ("air", "ferry", "traffic", "train"):
            # Roll off near-microphone turbulence and the shared engine band.
            layer = contour(layer, 147, .61, -5.8)
            # A few stretches of open quay lead away from the high walls.
            layer += harbor[:, None] * (filtered(layer, 194, 13610) - layer) * .76
            if name in ("traffic", "air"):
                layer *= db(-3.7 * harbor)[:, None]
            if name == "air":
                layer *= db(-4.6 * harbor + 2.6 * park + 1.95 * portwalk)[:, None]
                layer = contour(layer, 3314, .66, 1.71)
        if name == "water":
            # Short lapping sounds carry past the floats. The continuous
            # lower wash falls into the background across the plaza.
            shore = np.interp(
                scene, [139, 144, 151, 159, 166, 174, 199, 210, 216, 221, 227, 244,
                        253, 259, 270, 290, 305, 315, 321, 337],
                [3.3, 2.9, 8, 0, 0, 7.9, 6.8, 6.7, 1.3, 8, 6.3, 2.1, 8.8, 5.1,
                 1.1, 2.4, 7.8, 8.7, 2.3, 0])
            layer *= db(-7.8 + .56 * harbor + 8.51 * crossing + shore)[:, None]
        if name == "ferry":
            # At the terminal both catamarans are moored beyond the ramps.
            # Leave gaps between their engines for shore wash and concourse voices.
            passing = .08 + 1.35 * near(291, 308, 311, 323) + 1.07 * near(314, 322, 324, 335)
            passing *= .68
            layer *= passing[:, None]
        if name == "birds":
            layer *= db(3.58 * harbor)[:, None]
            layer *= (.81 + .72 * crossing + .22 * park)[:, None]
        if name == "traffic":
            layer *= db(-5.24 - 2.41 * platform - 2.21 * approach - 1.8 * crossing)[:, None]
            layer -= .28 * filtered(layer, 0, 195) * platform[:, None]
            layer *= db(-3.31 * harbor + 3.49 * crossing)[:, None]
            layer *= db(2.3 * ease(scene, 198, 224) - 2.25 * market)[:, None]
        if name == "train":
            layer *= db(-11.6 * harbor)[:, None]
            layer = contour(layer, 411, .78, -2.6)
            layer = contour(layer, 2640, 1.28, -2.91)
            gain_db = np.zeros_like(time)
            leaving = np.zeros_like(time)
            for arrival, departure, closing in stops:
                dwell = ease(time, arrival - 2, arrival) * ease(time, departure + 1.2, departure)
                warning = ease(time, closing - 1, closing - .73) * ease(time, closing + .31, closing)
                distant = ease(time, arrival - .8, arrival - 4)
                gain_db += 3.86 * dwell - 1.62 * warning - 8.5 * distant
                gain_db -= 5.2 * ease(time, departure, departure + 2.3)
                leaving += ease(time, departure - .5, departure + .71) * ease(time, departure + 4.8, departure + 2.6)
            layer -= .296 * filtered(layer, 1000, 3730) * leaving[:, None]
            layer *= db(gain_db)[:, None]
        if name == "voices":
            layer = contour(layer, 455, .66, -3.7)
            layer = contour(layer, 2330, .76, .19)
            layer = contour(layer, 3910, .65, -2.77)
            layer *= db(-2.6 + 1.8 * patio)[:, None]
            window = ndimage.uniform_filter1d((layer**2).mean(axis=1), int(.34 * RATE))
            speech = 10 * np.log10(np.maximum(window, 1.e-12))
            # A close voice carries across the quiet lawn much farther than
            # it does beside traffic. Ride the peaks without lowering the bed.
            excess = np.clip(speech[::480] + 49, 0, 9)
            reduction = np.interp(time, time[::480], ndimage.gaussian_filter1d(excess, 9))
            plaza = near(315, 321, 326, 332)
            layer *= db(1.9 * plaza - (.74 + .55 * park + .36 * crossing) * reduction)[:, None]
        if name == "bikes":
            layer *= db(-3.2 * crossing - 2.4 * park - 4.1 * harbor)[:, None]
        if name in ("stride", "steps"):
            layer = contour(layer, 233, .75, -3.3)
            layer *= db(-1.86 * harbor + 2.16 * patio)[:, None]
            # Reflections add a second sharp heel impact near the storefronts.
            # Attenuate only the upper part of the footfall through that block.
            layer += .49 * storefronts[:, None] * (filtered(layer, 0, 1510) - layer)
            layer *= db(-3.8 * storefronts - 2.1 * crossing - 1.8 * park)[:, None]
            layer += .49 * harbor[:, None] * (filtered(layer, 0, 2500) - layer)
        if name == "stride":
            layer -= .34 * filtered(layer, 1600, 11500)
            # Attenuate the footfalls during the accelerated stretches.
            speed = np.linalg.norm(np.gradient(listener.position[:, :2], axis=0), axis=1) * 60
            cruise = np.interp(time, listener.time, ease(speed, 1.8, 11.6))
            gait = 1.32 * np.sin(.68*time + np.sin(.37*time))
            layer *= db(-2.8 - 1.8 * platform - 6.6 * cruise + gait)[:, None]
        if name in ("game", "chant", "applause"):
            # Nearby claps and chants are in the plaza, clear of the brick facade.
            layer = filtered(layer, 136, 3560 if name == "game" else 5810)
            if name == "chant":
                layer = contour(layer, 1432, .81, -4.1)
                # The chant emerges as the listener rounds the gate, then
                # falls behind the arches at the end of the Portwalk.
                layer *= near(168.8, 171.8, 178.6, 187)[:, None]
            if name == "game":
                # The upper deck and the brick wall screen most of the
                # direct sound. Low frequencies diffract around the corner.
                layer = contour(layer, 392, .9, -1.36)
                layer = contour(layer, 1380, .65, -5.26)
                screened = filtered(layer, 0, 1500)
                layer += .65 * (screened - layer)
                layer *= db(-9.8 + 3.9 * park + 1.97 * portwalk)[:, None]
            if name == "applause":
                layer = .57 * layer + .43 * filtered(layer, 0, 2540, 1)
        mix += db(gain) * layer
    mix += (.437 - .377 * harbor)[:, None] * echoes(mix, street)
    # The microphones share more of the central sound field than a pair of
    # point receivers. Blend a little of the opposite ear below head-shadow
    # frequencies to keep low voices in place over speakers and headphones.
    mix += filtered(mix[:, ::-1] - mix, 0, 1931, 1) * .204
    mix = filtered(mix, 89, 16680)
    mix = contour(mix, 341, .86, -1.81)
    mix = contour(mix, 3150, .82, -.71)
    open_air = contour(mix, 321, .71, -2.8)
    mix += harbor[:, None] * (open_air - mix)
    # Wideband compression with a linked detector, so transients never move
    # the image toward the opposite ear. Leave the quiet spaces intact.
    power = (mix ** 2).mean(axis=1)
    level = np.sqrt(np.maximum(0, ndimage.uniform_filter1d(power, int(RATE * .46))))
    envelope = np.minimum(1.19, (db(-47.5) / np.maximum(level, .0001)) ** .355)
    mix *= (envelope * edges(time - FIRST, .68, .911))[:, None]
    mix *= db(28.4 + 3.71 * harbor)[:, None]
    peak = ndimage.maximum_filter1d(np.abs(mix).max(axis=1), int(RATE * .049))
    trim = np.minimum(1, db(-1.89) / np.maximum(peak, .001))
    trim = ndimage.uniform_filter1d(trim, int(RATE * .024))
    mix *= trim[:, None]
    # Keep a small amount of headroom for AAC intersample peaks.
    assert np.isfinite(mix).all() and np.max(np.abs(mix)) < .86
    levels_db = [10 * np.log10(np.mean(mix[i:i+5*RATE]**2)) for i in range(0, COUNT, 5*RATE)]
    print("RMS in 5s blocks", np.round(levels_db, 1))
    print("Peak dBFS", 20*np.log10(abs(mix).max()), "Peak limiting dB", 20*np.log10(trim.min()))
    print("Stereo correlation", np.corrcoef(mix.T)[0, 1])
    wavfile.write(ROOT / "master.wav", RATE, mix.astype(np.float32))
    wavfile.write(ROOT / "check.wav", RATE, np.int16(mix * 32767))


if __name__ == "__main__":
    master()
