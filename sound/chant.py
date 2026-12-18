"""A short four-syllable rally call assembled from glottal pulses and noise."""
import numpy as np
from acoustics import Track, listener, ease, edges, filtered, noise, normalized, phase, timebase, drift


def call(rng, pitch, scale):
    # The changing vocal tract shapes for /l ɛ t s/ /g oʊ/ /dʒ aɪ/ /ə n t s/.
    t = timebase(2.4)
    profile = np.array([
        [0, .04, 350, 1120, 2500], [.047, .43, 395, 1260, 2520],
        [.089, .9, 597, 1750, 2420], [.133, 1, 631, 1780, 2390],
        [.244, .91, 634, 1740, 2430], [.296, .43, 476, 1888, 2600],
        [.315, 0, 343, 1960, 2600], [.511, 0, 311, 1580, 2390],
        [.556, .27, 306, 1420, 2320], [.591, .83, 583, 1080, 2350],
        [.639, 1, 576, 926, 2370], [.742, .91, 501, 860, 2310],
        [.843, .76, 387, 872, 2280], [.917, .34, 328, 792, 2200],
        [.96, 0, 312, 798, 2110], [1.031, 0, 359, 1887, 2550],
        [1.13, .29, 361, 1840, 2380], [1.21, 1.04, 813, 1360, 2620],
        [1.282, 1.19, 841, 1317, 2612], [1.336, 1, 704, 1489, 2670],
        [1.425, .78, 491, 2011, 2730], [1.49, .38, 340, 2232, 2880],
        [1.516, .43, 390, 2077, 2720], [1.59, .9, 607, 1423, 2370],
        [1.69, .82, 573, 1438, 2390], [1.758, .53, 412, 1370, 2490],
        [1.793, .43, 305, 1483, 2500], [1.904, .25, 278, 1465, 2400],
        [1.938, 0, 339, 1791, 2600], [2.157, 0, 340, 1980, 2620]
    ])
    profile[:, 0] *= rng.uniform(.952, 1.049)
    profile[:, 0] += np.interp(profile[:, 0], [0,.52,1,1.6,2.35], rng.normal(0,.021,5))
    strength, f1, f2, f3 = [np.interp(t, profile[:,0], profile[:,i]) for i in range(1,5)]
    notes = np.interp(t, [0,.106,.3,.49,.612,.88,1.08,1.209,1.49,1.62,1.81,2.3],
                      [.72,1.021,.98,.69,.887,.82,.74,1.07,.97,.86,.73,.68])
    notes *= 1 + .03*drift(t,rng,15) + .018*drift(t,rng,115)
    fundamental = pitch*notes
    angle = phase(fundamental)
    breath = noise(t,rng,310,4080)
    wave = np.zeros_like(t)
    # A pitched source passed through the time-varying resonances of the
    # throat, mouth and lip aperture. Each voice has a different scale.
    for harmonic in range(1, 26):
        f = harmonic*fundamental
        weight = .063 / harmonic**1.38
        for center,width,level in ((f1,77,1.19),(f2,104,1.12),(f3,151,.641),(3391,243,.219)):
            weight += level / (1 + ((f-center*scale) / width)**2) / harmonic**.39
        wave += weight*np.sin(angle*harmonic + .038*np.sin(angle/2))
    wave = (wave+.089*breath)*strength*np.exp(.187*drift(t,rng,21))
    for start, end, low, high, gain in [
            (6, 7, 1750, 5470, .39), (6, 7, 4500, 9340, .28),
            (8, 9, 711, 2220, .165), (15, 17, 1640, 4420, .348),
            (15, 17, 2400, 6710, .091), (28, 29, 3970, 8850, .244)]:
        x = profile[start,0]
        y = profile[end,0]
        env = ease(t,x,x+.022)*ease(t,y,y-.087)
        wave += gain*noise(t,rng,low,high)*env
    return normalized(filtered(wave*edges(t,.031,.154),114,8530))


def fans():
    track = Track(97213)
    rng = track.rng
    for arrival in listener.elapsed_at([169.41, 177.16]):
        for j in range(24):
            pitch = rng.uniform(142,226) if j%3 else rng.uniform(228,332)
            wave = call(rng,pitch,rng.uniform(.9,1.06) if j%3 else rng.uniform(1.083,1.298))
            pan = rng.uniform(-.92, -.37) if j%4 else rng.uniform(-.31, .16)
            time = arrival+rng.normal(0,.047)
            wave = filtered(wave,181,rng.uniform(3150,5870))
            track.spot(wave,time,pan,rng.uniform(-65.3,-57.4),.27)
            track.spot(wave,time+rng.uniform(.09,.21),-pan,-77.8,.16)
    track.save("chant")


if __name__ == "__main__":
    fans()
