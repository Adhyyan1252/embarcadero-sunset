"""Continuous near-shore water, dock reflections, ferry, breeze and gulls."""
import numpy as np
from acoustics import (RATE, TAU, FIRST, DURATION, Track, read_track, db, drift, ease, edges, filtered,
                       noise, listener, phase, sum_at, timebase)


def atmosphere():
    track = Track(6723)
    rng = track.rng
    t = timebase(DURATION)
    gusts = np.exp(.152 * drift(t, rng, .46) + .096 * drift(t, rng, 1.15))
    clock = listener.scene_at(t + FIRST)
    shelter = .81 * np.interp(
        clock, [139, 152, 163, 172, 191, 201, 216, 224, 242, 259, 271, 283, 296, 314, 325, 345],
        [1.23, .96, 1.18, .63, .84, 1, .52, 1, 1.16, .61, .57, .72, 1.05, 1.07, .5, .43])
    canopy = np.zeros_like(t)
    for begin, end in ((128, 152), (181, 205), (219, 244), (278, 303), (326, 346)):
        canopy += ease(clock, begin, begin + 4) * ease(clock, end, end - 5)
    # Low turbulence is shared between both ears. Treble is uncorrelated.
    distant = noise(t, rng, 51, 317) * (.9 + .093 * drift(t, rng, .36))
    wind = noise(t, rng, 56, 154)
    for ear in (0, 1):
        breeze = .56 * wind + .55 * noise(t, rng, 59, 234)
        breeze += .4 * noise(t, rng, 273, 648) + .17 * noise(t, rng, 714, 2540)
        breeze += .056 * noise(t, rng, 2100, 8600)
        breeze *= shelter * gusts * np.exp(.086 * drift(t, rng, 1.34))
        city = distant + .51 * noise(t, rng, 112, 509)
        city += .27 * noise(t, rng, 435, 1152) + .072 * noise(t, rng, 1025, 3900)
        track.stereo[:, ear] += db(-43.5) * breeze + db(-44.8) * city
        # Sunlit palm fronds, with short clustered rustles in gusts.
        leaves = noise(t, rng, 900, 3130) + .47 * noise(t, rng, 3150, 8640)
        leaves *= np.exp(.27 * drift(t, rng, 3.83) + .17 * drift(t, rng, 16.8))
        track.stereo[:, ear] += db(-53.7) * leaves * gusts * canopy
    # The rumble of the double deck crosses the promenade above Pier 26.
    # Several independent streams of traffic from the upper and lower roads.
    for i in range(9):
        t = timebase(10.87)
        start = listener.elapsed_at(268) - 5.4 + (i - 4) * 1.17
        s = (t[::400] - 5.4) * rng.uniform(18.3, 24.1) * (-1 if i % 2 else 1)
        road = noise(t, rng, 61, 185) + .57 * noise(t, rng, 240, 593)
        road += .146 * noise(t, rng, 1020, 2440)
        road *= np.exp(.068 * drift(t, rng, 3.62)) * edges(t, 2.16, 2.29)
        track.source(road, start, -24 + .943*s, 533 + .332*s, 49 + (i % 2)*8,
                     rng.uniform(-45, -40), 53)
    track.save("air")


def bubbles(t, rng, count):
    """A bubble contracts as it rises. The smallest ring high and die fast."""
    wave = np.zeros_like(t)
    for _ in range(count):
        onset = rng.beta(1.74, 3.2) * t[-1]
        frequency = np.exp(rng.uniform(np.log(420), np.log(6650)))
        decay = rng.uniform(6.2, 17.5) / frequency
        tb = t[:int(5.7 * decay * RATE)]
        angle = TAU * frequency * tb * (1 + .034 * tb / decay)
        drop = np.sin(angle) * np.exp(-tb / decay)
        weight = rng.uniform(.18, 1) * (frequency / 900) ** .068
        sum_at(wave, round(onset * RATE), drop, weight)
    return wave


def lapping(rng):
    length = rng.uniform(.37, 1.13)
    t = timebase(length)
    edge = t / length
    turbulence = np.exp(.31 * drift(t, rng, 13) + .21 * drift(t, rng, 52))
    slope = rng.uniform(.163, .508)
    crest = ease(edge, 0, slope) * np.exp(-rng.uniform(3.8, 8) * np.maximum(edge - slope, 0))
    front = .086 * noise(t, rng, 179, 556) + .296 * noise(t, rng, 470, 1110)
    front += rng.uniform(.117, .331) * noise(t, rng, 1080, 3450)
    front += .137 * noise(t, rng, 3080, 8200)
    wash = (front * turbulence + .48 * bubbles(t, rng, rng.integers(97, 351))) * crest
    # A muffled slap, then a lighter receding fizz under the boards.
    hit = ease(edge, slope * .28, slope * .64) * ease(edge, slope + .11, slope)
    wash += hit * (.051 * noise(t, rng, 159, 470) + .119 * noise(t, rng, 645, 4211))
    # Irregular air pockets at the waterline contract rapidly as a curling
    # crest closes over them. Successive pockets ring at different pitches.
    for _ in range(rng.integers(4, 19)):
        depth = rng.uniform(.003, .016)
        ring = timebase(depth * 6)
        initial = rng.uniform(262, 1760)
        chirp = phase(initial * (1 + rng.uniform(.093, .48) * ring / depth))
        cavity = (np.sin(chirp) + .226 * np.sin(chirp * 1.986)) * np.exp(-ring / depth)
        offset = round(length * RATE * (slope + .495 * rng.random() ** 1.39))
        sum_at(wash, offset, cavity, rng.uniform(.196, .56))
    tail = np.exp(-((edge - .611) / .222) ** 2)
    wash += tail * .145 * (noise(t, rng, 235, 760) + noise(t, rng, 1250, 6600))
    return wash * edges(t)


def water():
    track = Track(5993)
    rng = track.rng
    t = timebase(DURATION)
    # The wave bed falls away behind the bulkhead buildings and returns at
    # the pier openings and the slips near the ferry landing.
    envelope = np.interp(
        listener.scene_at(t + FIRST),
        [132, 144, 150, 164, 171, 183, 196, 208, 216, 221, 232, 245, 255,
         263, 278, 296, 313, 321, 331, 350],
        [.51, .23, .71, 1, .71, .93, .67, .81, .21, .51, .35, .14, .83, .07, .11,
         .37, .93, .18, .16, .026])
    envelope *= 1 + .15 * drift(t, rng, .83)
    near = np.exp(.183 * drift(t, rng, .74) + .073 * drift(t, rng, 4.31))
    for ch in (0, 1):
        swirl = .31 * noise(t, rng, 78, 271) + .62 * noise(t, rng, 235, 810)
        swirl += .61 * noise(t, rng, 748, 2089) + .437 * noise(t, rng, 1904, 5840)
        swirl += .13 * noise(t, rng, 5300, 10800)
        track.stereo[:, ch] += db(-58.4) * swirl * near * envelope * edges(t, .03, 1.1)
    # Waves hit the fenders below the bridge, moving from front-left
    # to behind the listener. A second, softer sound returns off the pier.
    for pile in read_track("creek").itertuples():
        start = FIRST - rng.uniform(1, 3.4)
        while start < listener.elapsed_at(174):
            wave = filtered(lapping(rng), 104, 5490)
            swell = np.cos(1.43 * start - pile.station * .42)
            level = rng.uniform(-43.4, -39.5) + 1.94 * swell
            track.source(wave, start, pile.x, pile.y, pile.z, level, 4.52, 1.33)
            track.source(filtered(wave, 0, 1405), start + .053, pile.x - 3, pile.y,
                         pile.z + .52, level - 10.5, 4, 1.31)
            start += rng.uniform(.913, 2.62)
    # Wavelets are fixed to the shoreline in scene coordinates.
    for begin, finish, points in (
            (138, 158, [(-106,-796),(-78,-798),(-48,-796),(-4,-784),(22,-776),(42,-776)]),
            (167, 190, [(-146,-710),(-112,-695),(-83,-677),(-62,-666),(-17,-641),(15,-629)]),
            (192, 210, [(61,-532),(61,-498),(55,-464),(53,-425),(47,-394),(41,-337)]),
            (220, 227, [(10,-103),(11,-86),(14,-76)]),
            (250, 260, [(19,371),(13,386),(11,398),(8,411)]),
            (302, 321, [(-297,927),(-335,960),(-370,991),(-400,1014),(-415,1029)])):
        start, end = listener.elapsed_at([begin, finish])
        for x, y in points:
            time = start + rng.uniform(0, 1.3)
            while time < end:
                wave = filtered(lapping(rng), 154, 6950)
                swell = 2.5 * np.sin(2.16*time - .28*x)
                track.source(wave, time, x, y, .19, -43.2 + swell, 6.1, 1.36)
                time += rng.uniform(.72, 2.21)
    # Loose halyards knock on the masts, sometimes followed by a softer tap.
    for station, x, y in ((194.32, 64, -527), (197.5, 59, -475), (201.7, 54, -418),
                          (206.66, 42, -328)):
        time = listener.elapsed_at(station)
        tone = rng.uniform(697, 1044)
        for delay, scale in ((0, 1), (rng.uniform(.091, .311), .5)):
            u = timebase(.54)
            note = scale * np.exp(-11.2*u) * (np.sin(TAU*tone*u) + .45*np.sin(TAU*2.7*tone*u))
            note += 2.3*scale*noise(u, rng, 312, 4184)*np.exp(-97*u)
            track.source(note*edges(u, .001, .035), time + delay, x, y, 6.3, -48.8, 11)
    track.save("water")


def ferry():
    track = Track(72341)
    rng = track.rng
    # Both catamarans idle at the ferry terminal as the camera passes Pier 14.
    start = listener.elapsed_at(286) - 4
    for x, y in ((-347.89, 1105.82), (-425.40, 1180.97)):
        t = timebase(23)
        rate = rng.uniform(17.4, 19.1) + .21 * drift(t, rng, .62)
        rate += 2.9 * ease(t, 5, 9) * ease(t, 15, 11)
        pulse = phase(rate)
        motor = noise(t, rng, 76, 238) + .628 * noise(t, rng, 232, 733)
        for n in (4, 6, 8, 10, 14):
            motor += .32 * np.sin(n*pulse + rng.uniform(0, TAU))
        wash = .335 * noise(t, rng, 614, 1955) * np.exp(.27 * drift(t, rng, 3.11))
        track.source((motor + wash) * edges(t, 4, 6), start, x, y, 1.43, -41.4, 131)
    track.save("ferry")


def call(rng, duration, pitch, short=False):
    """A gull call starts with a noisy inhalation and breaks into a nasal yelp."""
    t = timebase(duration)
    u = t / duration
    frequency = pitch * np.interp(
        u, [0, .124, .218, .533, .79, 1],
        [.7, .96, 1.049, .954, .747, .55] if short else [.57, .94, 1.04, 1, .91, .726])
    # Vary the glissando as well as the fundamental. The longer notes
    # have a breathier onset and occasionally break during the release.
    break_at = rng.uniform(.51, .78)
    bend = np.interp(u, [0, .27, break_at, 1],
                     [rng.uniform(.89, 1.09), 1, rng.uniform(.945, 1.03), rng.uniform(.85, 1.08)])
    frequency *= bend * (1 + .014 * drift(t, rng, 31) + .005 * drift(t, rng, 137))
    angle = phase(frequency)
    air = noise(t, rng, 630, 2830) + .29 * noise(t, rng, 2600, 5610)
    # Upper partials enter with a slight delay, and decay earlier.
    edge = np.sin(angle) + rng.uniform(.2, .42) * np.sin(2 * angle + .26)
    edge += (.401 * np.sin(3 * angle) + .119 * np.sin(4 * angle)) * ease(u, .11, .51)
    edge *= ease(u, .074, .168) * ease(u, 1, .67) * np.exp(.088 * drift(t, rng, 21))
    edge *= 1 - rng.uniform(.1, .68) * np.exp(-((u - break_at) / .052) ** 2)
    voice = .62 * np.tanh(.87 * edge + .173 * air)
    voice *= edges(t, .026, duration * .397)
    return filtered(voice, 637, 4560)


def gulls():
    track = Track(9226)
    rng = track.rng
    for station, pitch, spacing, pan, level in (
            (143.42, 1053, (.46, .18), -.49, -51.6),
            (163.61, 967, (.41,), .81, -51.3),
            (196.13, 945, (.45, .22, .26), .44, -50.4),
            (255.61, 1146, (.49, .21), .55, -51.8),
            (314.25, 1166, (.31, .17), -.43, -50.3)):
        start = listener.elapsed_at(station)
        for i, duration in enumerate(spacing):
            note = call(rng, duration, pitch * rng.uniform(.92, 1.095), i > 0)
            track.spot(note, start, pan + .037 * i, level - .64 * i, .31)
            track.spot(filtered(note, 0, 2030), start + rng.uniform(.092, .201), -pan * .52, level - 19)
            start += duration + rng.uniform(.117, .266)
    track.save("birds")


if __name__ == "__main__":
    atmosphere()
    water()
    ferry()
    gulls()
