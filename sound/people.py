"""Footfalls from the animation clocks and off-axis game-day conversation."""
import numpy as np
from scipy import signal

from acoustics import (TAU, RATE, FIRST, DURATION, Track, edges, ease, noise, normalized,
                       phase, listener, read_track, sum_at, timebase, db,
                       drift, filtered, passes)


def foot(rng, weight, hard, scuff, left):
    t = timebase(.39)
    length = rng.uniform(.79, 1.22)
    heel = t * (1 + .042 * left) / length
    heel_envelope = ease(heel, 0, rng.uniform(.0037, .010)) * np.exp(-heel * rng.uniform(28, 47))
    pressure = heel_envelope * (
        .29 * noise(t, rng, 95, 241) + .36 * noise(t, rng, 209, 521) +
        .417 * hard * noise(t, rng, 735, 2781))
    # The hollow shoe cavity resonates marginally lower as the sole compresses.
    resonance = TAU * 113 * (1 - .15 * ease(t, 0, .037)) * heel / weight
    pressure += .053 * np.sin(resonance) * heel_envelope
    sole = heel - rng.uniform(.032, .095)
    contact = ease(sole, -.025, .009) * np.exp(-19 * np.maximum(0, sole))
    slap = .37 * noise(t, rng, 159, 521) + .73 * noise(t, rng, 725, 1590)
    slap += .42 * noise(t, rng, 1230, 4710) * hard
    pressure += rng.uniform(.245, .627) * contact * slap
    # Short individual grit clicks prevent the impact sounding like a drum.
    for _ in range(rng.integers(0, 7)):
        pos = round((.004 + rng.beta(1.2, 2.2) * .118) * RATE)
        u = t[:790]
        tick = np.exp(-u * rng.uniform(192, 789)) * noise(u, rng, 740, 6220)
        sum_at(pressure, pos, tick, rng.uniform(.041, .176) * hard)
    drag = np.exp(-((heel - .108) / .052) ** 2) + .35 * np.exp(-((heel - .29) / .056) ** 2)
    grit = noise(t, rng, 983, 3800) + .53 * noise(t, rng, 3100, 8390)
    pressure += 1.162 * scuff * drag * grit * np.exp(.27 * drift(t, rng, 49))
    return filtered(pressure, 106, 9820) * edges(t, .001, .041)


def strikes(times, cycles, heel):
    # Twice the gait frequency, one contact for each foot.
    k = np.arange(np.ceil((cycles[0] - heel) * 2), np.floor((cycles[-1] - heel) * 2) + 1)
    for j, t in zip(k, np.interp(heel + k * .5, cycles, times)):
        yield t, -1 if j % 2 else 1


def steps():
    track = Track(6242)
    rng = track.rng
    active = listener.time > FIRST - .7
    for start, side in strikes(listener.time[active], listener.cycle[active], .169):
        scene = listener.scene_at(start)
        roll = ease(scene, 143.5, 147.1)
        pressure = .92 * np.cos(2.56 * start + .71 * side) + .63 * side
        level = -41.3 + 3.61 * roll + pressure + rng.uniform(-5.81, 2.09)
        timing = start + .011 * np.cos(1.48 * start) + rng.uniform(-.017, .019)
        material = .677 + .143 * np.sin(.45 * start) + rng.uniform(-.156, .147)
        weight = .985 + rng.uniform(-.057, .043)
        scuff = rng.uniform(.033, .098) + (.163 if rng.random() < .13 else 0)
        wave = foot(rng, weight, material, scuff, side)
        walls = .084 + .103 * ease(scene, 168, 172) * ease(scene, 190, 187)
        walls += .085 * ease(scene, 323, 336)
        deck = ease(scene, 161.69, 162.37) * ease(scene, 165.9, 165.24)
        grass = ease(scene, 146, 145.19)
        if grass:
            u = timebase(len(wave) / RATE)
            brush = noise(u, rng, 1486, 7290) * np.exp(-17 * u) * edges(u, .044, .095)
            wave += grass * (.74 * filtered(wave, 0, 856) + .239 * brush - wave)
            level -= 3.6 * grass
        if deck:
            # Heel and toe excite different flexural modes in the timber.
            u = timebase(len(wave) / RATE)
            ring = np.zeros_like(u)
            for hz, gain, decay in ((142, .48, 26), (291, .21, 38), (567, .149, 55)):
                angle = TAU * hz * rng.uniform(.93, 1.07)
                for delay, amount in ((.008, 1), (.141, .41)):
                    age = np.maximum(0, u - delay)
                    ring += gain * amount * np.sin(angle * age) * np.exp(-age * decay)
            wave += deck * (.66 * (filtered(wave, 0, 2060) - wave) + .421 * ring)
        track.spot(wave, timing, side * .117, level, walls)
        # Fabric brushing the waist precedes the heel strike.
        t = timebase(.305)
        cloth = .58 * noise(t, rng, 379, 886) + noise(t, rng, 964, 2931)
        cloth += .651 * noise(t, rng, 3080, 8671)
        cloth *= np.exp(.21 * drift(t, rng, 22)) * edges(t, .14, .145)
        track.spot(cloth, timing - .211, side * .42, level - rng.uniform(21, 27.4))
    track.save("stride")

    neighbors = Track(1596)
    rng = neighbors.rng
    actors = read_track("fans")
    close = actors[(actors.t > FIRST - 1) & (actors.speed > .1) & (actors.dist < 16)]
    for _, person in passes(close):
        weight = rng.uniform(.89, 1.15)
        hard = rng.uniform(.55, 1.39)
        shuffling = rng.uniform(.069, .24)
        for start, side in strikes(person.t.to_numpy(), person.cycle.to_numpy(), .0):
            x = np.interp(start, person.t, person.x)
            y = np.interp(start, person.t, person.y)
            z = np.interp(start, person.t, person.z)
            wave = foot(rng, weight, hard, shuffling, side)
            neighbors.source(wave, start, x, y, z, -32.4 + rng.uniform(-3.6, 1.79), 1.5)
    neighbors.save("steps")


# Vowel resonance sets. These are phonetic sounds without words or recorded voices.
VOWELS = np.array([[750, 1130, 2480], [480, 1780, 2530], [335, 2190, 2990],
                   [528, 901, 2350], [327, 856, 2203], [620, 1450, 2370],
                   [490, 1420, 2500], [620, 1880, 2460], [388, 1150, 2270]])


def phrase(rng, pitch, count, scale, loud=0):
    """Articulate a breath group with formant transitions and unvoiced onsets."""
    durations = rng.uniform(.078, .224, count)
    durations[-1] *= 1.33
    length = durations.sum()
    t = timebase(length + .087)
    knots = np.cumsum(durations)
    centers = knots - .53 * durations
    emphasis = rng.uniform(0, 1, count)
    notes = pitch * (1.04 + .31 * loud + .223 * emphasis - .262 * centers / length)
    notes[-1] *= 1.195 if rng.random() < .31 else .94
    f = np.interp(t, centers, notes)
    f *= 1 + .022 * drift(t, rng, 16) + .011 * drift(t, rng, 62) + .004 * drift(t, rng, 470)
    position = np.mod(phase(f) / TAU, 1)
    # A comparatively slow opening and a short closing phase distribute
    # the excitation over the upper formants as well as the first two.
    open_fraction = .635 - loud * .098 + .028 * drift(t, rng, 21)
    u = np.minimum(position / np.clip(open_fraction, .38, .8), 1)
    peak = rng.uniform(.644, .803)
    glottis = np.where(u < peak, np.sin(np.pi*u/peak) / peak,
                       -np.sin(np.pi*(u-peak)/(1-peak)) / (1-peak))
    glottis = normalized(glottis) + .096 * rng.standard_normal(len(t))
    glottis *= .922 + .099 * drift(t, rng, 111)
    mouth = np.zeros_like(t)
    for i, end in enumerate(knots):
        start = end - durations[i]
        attack = rng.uniform(.011, .069)
        sustain = rng.uniform(.36, 1.0)
        vocal = min(len(t), round((end + .056) * RATE))
        a = max(0, round((start - .021) * RATE))
        local = t[a:vocal] - start
        excitation = glottis[a:vocal]
        vowel = VOWELS[rng.integers(0, len(VOWELS))] * scale * rng.uniform(.924, 1.059)
        if loud:
            vowel[0] *= 1 + loud * .19
        env = ease(local, -.021, attack) * ease(local, durations[i] + .048, durations[i] - .092)
        sonorant = .038 * filtered(excitation, 139, 581)
        for freq, band, gain in zip(vowel, (107, 131, 194), (.779, 1.241, 1.121)):
            b, aform = signal.iirpeak(freq, freq / band, fs=RATE)
            sonorant += gain * signal.lfilter(b, aform, excitation)
        voiced = sonorant * env * (.29 + sustain * .42 + .51 * emphasis[i])
        # Short gaps at stops and breathy onsets break up sustained vowels.
        if rng.random() < .57:
            voiced *= ease(local, attack*.63, attack + .021)
            burst = noise(local, rng, 814, 4791) * .052
            voiced += burst * ease(local, 0, .004) * np.exp(-81 * np.maximum(0, local))
        if rng.random() < .62:
            hiss = rng.choice([1840, 2950, 4090])
            friction = noise(local, rng, int(hiss - 450), int(hiss + 2260))
            transient = ease(local, -.021, .001) * ease(local, attack + .031, .003)
            voiced += rng.uniform(.038, .146) * friction * transient
        mouth[a:vocal] += voiced
    return filtered(mouth, 109, 6210) * edges(t, .02, .071)


def babble(rng, duration, rate, scale=1.0, excited=False):
    murmur = np.zeros(round(duration * RATE))
    t = -1.64
    while t < duration:
        pitch = rng.uniform(97, 149) if rng.random() < .58 else rng.uniform(169, 249)
        size = (1.14 if pitch > 160 else .98) * scale
        voice = phrase(rng, pitch, rng.integers(3, 10), size, .88 if excited else .16)
        sum_at(murmur, round(t * RATE), voice, rng.uniform(.39, 1))
        t += rng.uniform(.39, 1.48) / rate
    return normalized(murmur)


def conversation():
    people = Track(81121)
    rng = people.rng
    actors = read_track("fans")
    # Individual voices enter briefly as the camera passes each group.
    for who in (949580, 949210, 949202, 949203, 910659, 910631, 617210, 8716,
                952297502, 1562055007, 2398756390, 65401, 65410):
        data = actors[actors.id == who]
        if data.empty:
            continue
        woman = data.gender.iloc[0]
        pitch = rng.uniform(175, 227) if woman else rng.uniform(94, 146)
        size = rng.uniform(1.06, 1.18) if woman else rng.uniform(.88, 1.04)
        # Start just before passing, so the voice moves with the speaker.
        nearest = data.loc[data.dist.idxmin(), "t"]
        start = nearest - rng.uniform(.14, .63)
        wave = phrase(rng, pitch * rng.uniform(.919, 1.097), rng.integers(3, 8), size)
        path = start + np.arange(0, len(wave), RATE // 120) / RATE
        x = np.interp(path, data.t, data.x)
        y = np.interp(path, data.t, data.y)
        z = np.interp(path, data.t, data.z) + 1.57
        # Keep individual vowels behind the traffic. Distant voices are
        # more intelligible in the gaps between cars and rolling stock.
        wave = .79 * wave + .21 * filtered(wave, 580, 4460)
        people.source(normalized(wave), start, x, y, z, rng.uniform(-51.8, -46.9), 3.1)
    for ear in (0, 1):
        t = timebase(DURATION)
        bed = babble(rng, DURATION, 4.51)
        crowd = filtered(bed, 225, 4830)
        crowd += .072 * noise(t, rng, 293, 880) + .06 * noise(t, rng, 792, 1545)
        crowd *= np.exp(.237 * drift(t, rng, 1.27) + .15 * drift(t, rng, .38))
        # Voices build toward the stadium and the marketplace.
        density = np.interp(
            listener.scene_at(t + FIRST),
            [139, 145, 155, 166, 173, 190, 206, 216, 231, 245, 253, 261, 271, 281,
             291, 301, 315, 325, 336],
            [1.08, 1.54, 2.32, 2.9, 4.52, 3.17, 2.5, 3.4, 2.34, 1.47, 3.69, 3.78,
             1.78, 2.95, 1.87, 2.58, 2.12, 3.91, 5.74])
        people.stereo[:, ear] += crowd * density * db(-68.3)
    people.save("voices")


def tableware():
    """Damped partials of crockery and the short sound of cups touching wood."""
    track = Track(71531)
    rng = track.rng
    for station, x, y in ((252.21, 17.2, 360.7), (259.98, 6.75, 436.64),
                          (335.37, -561.18, 1152.8)):
        start = listener.elapsed_at(station)
        # A dull double contact on the table followed by a lighter clink.
        t = timebase(.16)
        wood = .71 * noise(t, rng, 261, 874) + .32 * noise(t, rng, 941, 3119)
        wood = wood * edges(t, .0014, .071) * np.exp(-t * 45.3)
        track.source(wood, start, x, y, 4.32, -42.2, 3.45)
        for onset, gain in ((.032, -48.1), (rng.uniform(.148, .344), -45.7)):
            t = timebase(.427)
            base = rng.uniform(1187, 1997)
            ring = noise(t, rng, 1850, 9520) * np.exp(-t * 241)
            for ratio, level in ((1, .61), (1.74, .342), (2.81, .24), (4.133, .183)):
                component = np.sin(TAU * base * ratio * t)
                ring += level * component * np.exp(-t * (11.7 + 6.1 * ratio))
            track.source(ring * edges(t, .0007, .21), start + onset, x, y, 4.46, gain, 3.45)
    track.save("tableware")


if __name__ == "__main__":
    steps()
    conversation()
    tableware()
