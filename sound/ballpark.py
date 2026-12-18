"""The game heard across several blocks and reflected by the brick frontage."""
import numpy as np
from scipy import signal

from acoustics import (RATE, TAU, FIRST, END, Track, db, drift, ease, edges, filtered,
                       listener, noise, normalized, phase, sum_at, timebase)
from people import babble, phrase


def organ(rng):
    # Short original rising cue. Drawbar ranks enter and release independently.
    melody = [(53, 60, 69, 72), (57, 60, 65, 69), (53, 60, 69, 72),
              (58, 62, 65, 74), (55, 60, 64, 76), (55, 60, 64, 76), (53, 60, 69, 77)]
    starts = [0, .265, .546, 1.14, 1.56, 1.814, 2.352]
    phrase_wave = np.zeros(int(4.1 * RATE))
    for i, (chord, start) in enumerate(zip(melody, starts)):
        t = timebase([.248, .219, .416, .363, .192, .201, .69][i])
        for note in chord:
            f = 440 * 2 ** ((note - 69) / 12)
            rotor = 2 * np.pi * 5.8 * (start + t)
            angle = phase(f * (1 + .00217 * np.sin(rotor)))
            wave = .32 * np.sin(angle * .5) + .873 * np.sin(angle)
            wave += .418 * np.sin(angle * 2) + .263 * np.sin(3 * angle)
            wave += .104 * np.sin(4 * angle + 1.13) + .16 * np.sin(1.5 * angle)
            wave *= edges(t, .013, .068) * (1 + .087 * np.cos(rotor))
            sum_at(phrase_wave, round((start + rng.uniform(.002, .016)) * RATE), wave)
    return normalized(phrase_wave)


def stand(rng, length, voices):
    # Independent shouts with a pitch break on the onset and two vowel bands.
    # Work at 12 kHz until the stadium's distance has filtered off the highs.
    rate = 12000
    section = np.zeros(int(rate * length))
    for _ in range(voices):
        duration = rng.uniform(.368, 1.941)
        start = rng.uniform(-1.67, length)
        t = np.arange(round(rate * duration)) / rate
        sex = rng.uniform(.891, 1.283)
        pitch = rng.uniform(149, 306) * sex
        turn = rng.uniform(.096, .273)
        f = pitch * (1 + rng.uniform(.18, .43) * ease(t, 0, turn))
        f *= 1 - rng.uniform(.09, .479) * ease(t, turn, duration)
        f *= 1 + .033 * drift(t, rng, 18) + .024 * drift(t, rng, 47)
        angle = np.cumsum(f) * TAU / rate
        excitation = rng.standard_normal(len(t)) * .33
        for harmonic in range(1, 9):
            excitation += np.sin(angle * harmonic) / harmonic ** .749
        voice = .11 * excitation
        for center, gain in ((rng.uniform(574, 911), 2.43), (rng.uniform(1068, 1880), 2.74), (rng.uniform(2120, 2810), 1.91)):
            b, a = signal.iirpeak(center * sex, rng.uniform(3.4, 6.8), fs=rate)
            voice += gain * signal.lfilter(b, a, excitation)
        pressure = np.tanh(.71 * voice) * edges(t, rng.uniform(.066, .29), duration * .37)
        pressure *= np.exp(.21 * drift(t, rng, 13) + .11 * drift(t, rng, 75))
        sum_at(section, round(start * rate), pressure, rng.uniform(.437, 1.09))
    return normalized(signal.resample_poly(section, 4, 1))


def impulse(rng):
    t = timebase(1.57)
    tail = noise(t, rng, 146, 2660) * np.exp(-5.81 * t) * ease(t, .071, .169)
    tail *= .547 / np.linalg.norm(tail)
    for delay, level in ((0, .79), (.051, .294), (.104, .281), (.261, .227), (.428, .103)):
        tail[round(delay * RATE)] += level
    return tail


def local_cheer(track, onset, side, frequency, duration, level):
    """A few open-throated rising calls answering the roar from the stands."""
    rng = track.rng
    t = timebase(duration)
    u = t / duration
    contour = np.interp(u, [0, .08, .26, .51, .77, 1], [.72, .879, 1.068, 1.136, 1.032, .81])
    fundamental = frequency * contour * np.exp(.056 * drift(t, rng, 21) + .017 * drift(t, rng, 111))
    a = phase(fundamental)
    wave = np.zeros_like(t)
    # Round the lips during the rising part of the vowel, then relax them
    # again on the way down. Broad resonance bands track the harmonics.
    mouth = np.sin(np.pi * u ** .67)
    for h in range(1, 12):
        f = fundamental * h
        main = np.exp(-((f - (726 - 274 * mouth)) / 201) ** 2)
        overtone = np.exp(-((f - (1348 - 493 * mouth)) / 287) ** 2)
        weight = (1.86 * main + 1.071 * overtone + .376) / h ** .638
        wave += weight * np.sin(a * h + rng.uniform(0, TAU))
    wave += .158 * noise(t, rng, 414, 2403)
    envelope = edges(t, duration * .213, duration * .37) * np.exp(.184 * drift(t, rng, 19))
    # Breath noise and a shallow break in voicing at the vowel crest.
    # Several low-level shouts overlap, without a sustained solo whistle.
    air = noise(t, rng, 515, 3089)
    envelope *= 1 - rng.uniform(.29, .76)*np.exp(-((u-rng.uniform(.38,.66))/.079)**2)
    wave = .54*np.tanh(.53*wave) + .22*air + .092*noise(t, rng, 2129, 5006)
    track.spot(wave * envelope, onset, side, level-4.2, .213)


def applause():
    """A small group on the plaza reacting to the sound from the stands."""
    track = Track(892557)
    rng = track.rng

    def clap(palm):
        t = timebase(.136)
        # Slightly cupped hands produce a lower, more resonant slap.
        impact = noise(t, rng, 725, 2180) * palm
        impact += .738 * noise(t, rng, 1912, 4812) + .39 * noise(t, rng, 5011, 9021)
        impact *= np.exp(-t * rng.uniform(114, 230))
        f = (1430 - 532 * palm) * rng.uniform(.91, 1.09)
        bowl = np.sin(TAU * f * t) * np.exp(-216 * t)
        impact += .637 * bowl
        # Fingers close just before and after the palm.
        for _ in range(rng.integers(2, 5)):
            offset = round(rng.uniform(.0014, .011) * RATE)
            strike = noise(t, rng, 1730, 6930) * np.exp(-t * 334)
            sum_at(impact, offset, strike, rng.uniform(.16, .49))
        return impact * edges(t, .00029, .03)

    # Local claps follow the roar at the gate and along the Portwalk.
    for when, count in [(listener.elapsed_at(168.6), 6), (listener.elapsed_at(187.72), 4)]:
        for _ in range(count):
            side = rng.uniform(-.86, -.11)
            palm = rng.uniform(.41, 1)
            arrival = when + rng.uniform(-.04, .18)
            level = rng.uniform(-48.2, -37.6)
            for beat in (0, .532, 1.087, 1.34, 1.618):
                track.spot(clap(palm), arrival + beat + rng.normal(0, .027),
                           side, level + rng.normal(0, 2), .32)
    response = listener.elapsed_at(175.77) + .57
    for _ in range(14):
        side = rng.uniform(-.946, .923)
        onset = response + rng.uniform(0, .94)
        palm = rng.uniform(.37, 1.04)
        period = rng.uniform(.182, .378)
        level = rng.uniform(-44.7, -36.1)
        while onset < response + 2.37:
            track.spot(clap(palm), onset, side, level+rng.uniform(-2.9, 1.9), .17)
            onset += period * rng.uniform(.87, 1.22)
            period *= 1.015
    for offset, side, pitch, duration, level in [
            (-4.47, .23, 2340, .287, -52.3), (.07, -.39, 2183, .349, -45.9),
            (1.57, .59, 2407, .497, -49.6)]:
        t = timebase(duration)
        u = t / duration
        arc = np.interp(u, [0, .071, .46, .82, 1], [.76, .98, 1.02, .981, .857])
        a = phase(pitch * arc * (1 + .009 * drift(t, rng, 153)))
        trill = np.sin(a) + .161 * np.sin(2*a) + .214 * noise(t, rng, 2030, 5161)
        trill *= 1 + .216 * np.sin(TAU * 37 * t) + .147 * drift(t, rng, 61)
        track.spot(trill * edges(t, .06, .085), response + offset, side, level-16.9, .22)
    for offset, side, pitch, duration, level in [
            (-4.21, -.413, 242, .51, -49.6), (.21, .64, 295, .65, -41.9),
            (.67, -.35, 381, .741, -41.4), (1.37, .13, 235, .49, -44.3),
            (1.97, -.662, 312, .795, -43.3)]:
        local_cheer(track, response + offset, side, pitch, duration, level)
    track.save("applause")


def game():
    track = Track(7000)
    rng = track.rng
    start = FIRST - 6
    # Pad through the next second so the 12 kHz stands and 48 kHz
    # crowd have identical duration after upsampling.
    length = min(int(np.ceil(listener.elapsed_at(221))), END + 1) - start
    t = timebase(length)
    clock = t + start
    route = listener.scene_at(clock)
    # Vary distance and screening along the route. Keep voices, claps,
    # organ and PA at their natural pitch and cadence during speed ramps.
    roar = np.zeros_like(t)
    for station, amount, decay in ((141.2, .77, 1.69), (160.5, .47, 1.61),
                                   (167.31, .7, 1.72), (175.77, 1.57, 3.16)):
        age = clock - listener.elapsed_at(station)
        # The response spreads across the stands. Close to the stadium
        # the quieter first rows are distinguishable before the peak.
        reaction = .26 * ease(age, -.11, .49) + .74 * ease(age, .05, 1.31)
        roar += amount * reaction * np.exp(-np.maximum(0, age - 1.167) / decay)
    cheers = (.196 + roar) * np.exp(.108 * drift(t, rng, 2.2))
    crowd = babble(rng, length, 3.1, excited=True) * .671
    crowd += .529 * stand(rng, length, round(13 * length))
    crowd += .027 * noise(t, rng, 281, 534) + .079 * noise(t, rng, 476, 932)
    crowd += .137 * noise(t, rng, 712, 1644) + .149 * noise(t, rng, 1700, 3300)
    crowd *= cheers
    # The large group resolves into individual yells and whistles at its peaks.
    for i in range(round(2.48 * length)):
        offset = rng.uniform(.1, length - .4)
        intensity = float(roar[round(offset * RATE)])
        if intensity < .25:
            continue
        u = timebase(rng.uniform(.28, 1.34))
        f = rng.uniform(182, 441)
        bend = np.sin(np.pi * (u / u[-1]) ** .61)
        a = phase(f * (.924 + rng.uniform(.25, .67) * bend + .018 * drift(u, rng, 47)))
        wave = .419 * np.sin(a) + .53 * np.sin(2*a) + .294 * np.sin(3*a) + .37 * noise(u, rng, 702, 3109)
        if rng.random() < .23:
            wave = .117 * np.sin(a * 3.23) * (1 + .311 * np.sin(TAU * 27.1 * u))
        wave *= edges(u, .084, .259) * np.exp(.124 * drift(u, rng, 29))
        sum_at(crowd, round(offset * RATE), wave, rng.uniform(.102, .367) * intensity)
    for i in range(round(51 * length)):
        offset = rng.uniform(.0, length - .2)
        intensity = float(roar[round(offset * RATE)])
        u = timebase(.098)
        clap = (noise(u, rng, 567, 1416) + noise(u, rng, 1857, 4370)) * np.exp(-79 * u)
        sum_at(crowd, round(offset * RATE), clap, rng.uniform(1.24, 3.562) * intensity)
    for station, strength in ((141.2, 2.58), (175.77, 3.87)):
        when = listener.elapsed_at(station) - .31
        u = timebase(.21)
        crack = 1.46 * noise(u, rng, 502, 3614) * np.exp(-137 * u)
        crack += (.46 * np.sin(TAU * 1301 * u) + .67 * np.sin(TAU * 447 * u)) * np.exp(-69 * u)
        sum_at(crowd, round((when - start) * RATE), crack, strength)
    # An indistinct, band-limited announcer on the ballpark PA.
    for when in listener.elapsed_at([148.45, 167.61, 170.11, 192.87]):
        speech = phrase(rng, 128.3, rng.integers(5, 10), .949, .57)
        sum_at(crowd, round((when - start) * RATE), normalized(speech), .856)
    sum_at(crowd, round((listener.elapsed_at(154.6) - start) * RATE), organ(rng), .81)
    stadium = filtered(crowd, 239, 3850)
    direct = signal.oaconvolve(stadium, impulse(rng))[:len(t)]
    # The open right field projects across Mission Creek. The brick
    # frontage screens it as the camera rounds the corner to the marina.
    cove = ease(route, 193, 181)
    rise = np.interp(route, [139, 154, 162, 170, 184, 194, 203, 216],
                     [.29, .36, .457, .75, .79, .45, .19, 0])
    track.source(direct * rise * (1 - cove), start, -54, -544, 22, -42.3, 131)
    track.source(direct * rise * cove, start, -93, -645, 21, -43.7, 130)
    for ch in (0, 1):
        distant = signal.oaconvolve(stadium, impulse(rng))[:len(t)]
        diffuse = noise(t, rng, 241, 792) * cheers * .129 + .058 * noise(t, rng, 470, 1751)
        delay = round((start - FIRST + .591 + .027 * ch) * RATE)
        sum_at(track.stereo[:, ch], delay, (diffuse + .34 * distant) * rise, db(-54.6))
    # Local clapping and calls are mixed separately in applause().
    track.save("game")


if __name__ == "__main__":
    game()
    applause()
