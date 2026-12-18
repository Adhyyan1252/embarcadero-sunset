"""Embarcadero traffic, light rail and bicycle passes in camera coordinates."""
import numpy as np

from acoustics import (RATE, TAU, FIRST, END, Track, drift, ease, edges, listener,
                       noise, phase, read_track, sum_at, timebase, passes, rail_visits)


def traffic():
    track = Track(1154)
    rng = track.rng
    cars = read_track("road")
    for _, car in passes(cars):
        start = car.t.iloc[0]
        t = timebase(car.t.iloc[-1] - start)
        if len(t) < RATE // 3 or start > END or car.t.iloc[-1] < FIRST - 1:
            continue
        time = t + start
        count = time[::400]
        x = np.interp(count, car.t, car.x)
        y = np.interp(count, car.t, car.y)
        dist = listener.relative(count, x, y, .77 + 3.195)[0]
        if dist.min() > 66:
            continue
        speed = np.interp(time, car.t, car.speed)
        large = car.model.iloc[0] in (4, 5, 7)
        electric = car.electric.iloc[0]
        # The tire cavity, tread and small fluctuations in asphalt texture
        # dominate the spectrum at a steady 22 mph.
        road = .33 * noise(t, rng, 119, 359) + .355 * noise(t, rng, 307, 646)
        road += rng.uniform(.26, .56) * noise(t, rng, 641, 1090)
        road += rng.uniform(.19, .41) * noise(t, rng, 1047, 2042)
        road += .157 * noise(t, rng, 2160, 6050)
        contact = phase(speed * rng.uniform(.393, .544))
        roll = 1 + .037 * np.sin(contact) + .027 * np.cos(contact * 2.05)
        road *= roll * np.exp(.081 * drift(t, rng, 10.1) + .098 * drift(t, rng, 2.3))
        # The high-frequency tire patch is partly hidden by the body,
        # becoming most audible as the car draws level with the listener.
        contact_gain = np.interp(t, count-start, np.clip(17.6 / dist, .34, 1))
        road *= .82 * (speed / 10.2) ** 1.87 * contact_gain
        cavity = phase((205 if large else 224) + rng.uniform(-15, 9) + 4.2 * drift(t, rng, 7))
        road += .081 * np.sin(cavity + .507 * np.sin(contact))
        if electric:
            motor = .051 * np.sin(phase(speed * rng.uniform(57, 81)))
            motor += .158 * noise(t, rng, 371, 1195)
        else:
            drive = rng.uniform(1.87, 3.47)
            rate = (speed * drive + 3.5) * (1 + .0064 * drift(t, rng, 3.1))
            rpm = phase(rate)
            firing = 3 if large else 2
            pulse = np.sin(rpm * firing)
            motor = .31 * np.sin(rpm) + .93 * pulse + .451 * np.sin(2 * firing * rpm)
            motor += .35 * np.sin((firing + 1.5) * rpm) + .32 * np.sin(4 * firing * rpm)
            motor += (.57 + .21 * pulse) * noise(t, rng, 65, 261)
            motor += .31 * noise(t, rng, 196, 421)
            motor *= rng.uniform(.31, .66) * (1.38 if large else 1)
            motor *= 1 + .17 * drift(t, rng, .64)
        # The two expansion joints and the pitched hum of an open steel
        # deck move with each axle. Apply propagation to the result once.
        bridge = car.station.iloc[0] > -900
        if bridge:
            station = np.interp(time, car.t, car.station)
            on_grid = ease(station, 169.65, 170.12) * ease(station, 213.236, 212.77)
            lattice = phase(speed * (1.0 / .051) * (1 + .012 * drift(t, rng, 12)))
            ringing = np.sin(lattice) * .079 + np.sin(2 * lattice) * .035
            rumble = .35 * noise(t, rng, 109, 287) + .157 * noise(t, rng, 442, 1720)
            road += (ringing + rumble) * on_grid
        # Shallow utility cuts, front and rear axle crossings.
        joints = (169.65, 213.236) if bridge else (-49.31, -95.74)
        axis = station[::400] if bridge else y
        for joint in joints:
            k = np.flatnonzero(np.diff(np.sign(axis - joint)))
            if not len(k):
                continue
            speed_here = max(speed[k[0] * 400], .25)
            for axle in (0, 1):
                ts = timebase(.182)
                offset = k[0] * 400 + round(axle * RATE * rng.uniform(2.43, 2.92) / speed_here)
                slap = noise(ts, rng, 90, 349) + .51 * noise(ts, rng, 543, 1980)
                sum_at(road, offset, slap * np.exp(-33 * ts), rng.uniform(.65, 2.11))
        body = (road + .81 * motor) * edges(t, .21, .29)
        level = -42.3 + rng.uniform(-3.2, 2.3) + (1.13 if large else 0)
        track.source(body, start, x, y, 3.74, level, 10, 1.44)
        if car.id.iloc[0] == 49835 and start < 41.12 and time[-1] > 41.41:
            # A quick, distant double tap as the pickup approaches the plaza.
            for onset, duration in ((41.12, .142), (41.41, .219)):
                u = timebase(duration)
                horn = np.zeros_like(u)
                for hz in (405, 503):
                    pitch = phase(hz * (.979 + .021 * ease(u, 0, .031)))
                    horn += np.sin(pitch) + .54 * np.sin(2 * pitch) + .24 * np.sin(3 * pitch)
                horn *= edges(u, .021, .048)
                line = onset + u[::400]
                track.source(horn, onset, np.interp(line, car.t, car.x),
                             np.interp(line, car.t, car.y), 4.18, -30.9, 29)
    track.save("traffic")


def bell(rng):
    t = timebase(2.21)
    pressure = np.zeros_like(t)
    # Off-centre clapper on a bronze bell. The doublets drift against one
    # another as the shorter-lived upper modes die away.
    for f, gain, lifetime in ((624, .43, .452), (991, 1, .39), (1438, .647, .349),
                              (1935, .38, .291), (2663, .18, .185), (3691, .11, .141)):
        note = np.sin(TAU * f * t) + .642 * np.sin(TAU * (f + rng.uniform(1.89, 6.3)) * t)
        pressure += gain * note * np.exp(-t / lifetime)
    pressure += 1.35 * noise(t, rng, 510, 4790) * np.exp(-145 * t)
    return pressure * edges(t, .0008, .14)


def platform(track, data):
    """The first sliding leaf, warning tones and the two separate sets of steps."""
    rng = track.rng
    times = data.t.to_numpy()
    moving = data.doors.to_numpy()
    opening = times[np.flatnonzero(moving > .002)[0]]
    closing = times[np.flatnonzero(moving > .992)[-1]]
    # Sample the doorway in world coordinates on each stretch of track.
    x = np.interp(opening, data.t, data.door_x)
    y = np.interp(opening, data.t, data.door_y)
    opened = times[np.flatnonzero(moving > .992)[0]]
    closed = times[np.flatnonzero(moving > .002)[-1]]
    for start, duration in [(opening, opened - opening), (closing, closed - closing)]:
        t = timebase(duration + .48)
        pos = np.interp(t + start, times, moving)
        motor = np.abs(np.gradient(pos)) * RATE * duration / 1.36
        f = 127 + 119 * motor + 4 * drift(t, rng, 9)
        angle = phase(f)
        gear = (.109 * np.sin(angle) + .045 * np.sin(3 * angle) + .014 * np.sin(8 * angle))
        grain = .44 * noise(t, rng, 160, 512) + .156 * noise(t, rng, 670, 2910)
        slide = motor * (gear + grain * np.exp(.14 * drift(t, rng, 37)))
        for tick, level in [(0, 1.07), (.101, .61), (duration - .067, 1.26), (duration, 1.51)]:
            u = timebase(.253)
            latch = noise(u, rng, 128, 453) + .431 * noise(u, rng, 644, 2341)
            latch += .39 * np.sin(TAU * 581 * u)
            sum_at(slide, round(tick * RATE), latch * np.exp(-41 * u), level)
        track.source(slide * edges(t, .004, .07), start, x, y, 5.37, -35.6, 5.7)
    for start in (closing - .79, closing - .483, closing - .184):
        u = timebase(.243)
        alarm = .82 * np.sin(TAU * 932 * u) + .096 * np.sin(TAU * 1864 * u)
        track.source(alarm * edges(u, .014, .093), start, x, y, 6.05, -43.5, 5.4)
    t = timebase(.78)
    air = noise(t, rng, 780, 4270) + .533 * noise(t, rng, 370, 1441)
    air *= np.exp(-3.55 * t) * edges(t, .091, .21)
    track.source(air, opening - .41, x, y, 4.04, -36, 3.82)
    # The open doors expose the sound of the occupied interior until the
    # seals close. Its level and position follow the nearest aperture.
    from people import babble
    t = timebase(closing - opening + 1.65)
    inside = babble(rng, t[-1] + 1/RATE, 3.64)
    inside += .49 * noise(t, rng, 121, 417) + .233 * noise(t, rng, 390, 1318)
    aperture = np.interp(t + opening, times, moving)
    track.source(inside * np.sqrt(aperture), opening, x, y, 5.56, -43.6, 2.64)
    from people import foot
    for n, offset in enumerate(np.arange(opened - opening, closing - opening, .47)):
        shoe = foot(rng, .96, .78, .049, (-1) ** n)
        track.source(shoe, opening + offset, x + .6, y, 4.1, -33.9, 1.8)


def trains():
    track = Track(3419)
    for path in rail_visits():
        if path.t.iloc[-1] >= FIRST - 1:
            train_run(track, path)
    track.save("train")


def train_run(track, path):
    rng = track.rng
    stopped = path.loc[path.speed < .001, 't']
    arrival, departure = stopped.iloc[0], stopped.iloc[-1]
    start = path.t.iloc[0]
    t = timebase(path.t.iloc[-1] - start)
    time = start + t
    nose = np.interp(time, path.t, path.along)
    speed = np.interp(time, path.t, path.speed)
    for car in (0, 1):
        center = nose + (car + .5) * 22.86
        v = speed / 10.21
        rotation = phase(speed / 2.014)
        # Mechanical wheel roar and broad-band contact at the railhead.
        body = noise(t, rng, 54, 148) + .732 * noise(t, rng, 132, 335)
        flange = noise(t, rng, 471, 995) + .44 * noise(t, rng, 1147, 3116)
        rail = body * (.136 + .624 * v) + flange * (.037 + .348 * v ** 1.71)
        rail *= (1 + .058 * np.cos(rotation + car * 1.74) + .096 * drift(t, rng, 13))
        rail += (.128 + .2 * v) * noise(t, rng, 259, 491)
        drive = phase(speed * (29.26 + .18 * car))
        inverter = .37 * np.sin(2 * drive) + .23 * np.sin(3 * drive)
        inverter += .201 * np.sin(4 * drive + .21 * np.sin(rotation))
        inverter += .28 * np.sin(drive) + .113 * np.sin(6 * drive)
        traction = .93 - .69 * ease(v, .78, 1.0)
        rail += .135 * inverter * ease(v, .0, .14) * traction
        squeal = (.14 * np.sin(phase(1083 + 63 * v + 3 * drift(t, rng, 11))) +
                  .074 * np.sin(phase(2279 + 127 * v + 11 * drift(t, rng, 8))))
        # Regenerative deceleration gives way to friction braking
        # only during the final low-speed approach.
        brake = ease(time, arrival - 2.64, arrival - .61) * ease(time, arrival, arrival - .32)
        friction = noise(t, rng, 673, 1689)
        flutter = .71 + .28 * np.tanh(drift(t, rng, 18))
        rail += (.018 * squeal * flutter + .036 * friction) * brake
        # A pair of clacks at each joint for each of three wheel trucks.
        for truck in (-8.39, 0, 8.39):
            for joint in (-147.34, -113.63, -78.31, -43.18, -8.22, 25.4, 60.91, 96.32):
                crossing = np.flatnonzero(np.diff(np.sign(center + truck - joint)))
                if not len(crossing):
                    continue
                index = crossing[0]
                for axle in (0, 1):
                    delay = int(axle * 1.89 * RATE / max(1, speed[index]))
                    u = timebase(.21)
                    knock = noise(u, rng, 100, 510) + .64 * noise(u, rng, 746, 3509)
                    knock += .814 * np.sin(TAU * 187 * u) + .391 * np.sin(TAU * 799 * u)
                    knock *= np.exp(-28.35 * u) * edges(u, .002, .041)
                    sum_at(rail, index + delay, knock, v[index] * rng.uniform(.43, 1.31))
        rail *= edges(t, .64, .856) * (.53 + .47 * ease(speed, 0, 3))
        x = np.interp(time[::400], path.t, path[f'x{car+1}'])
        y = np.interp(time[::400], path.t, path[f'y{car+1}'])
        track.source(rail, start, x, y, 3.87, -38.2, 13.4, 1.23)
        # Fans on each roof continue at the station, providing a steady
        # lower register below the doors and the bell.
        fan = noise(t, rng, 69, 178) + .451 * noise(t, rng, 216, 649)
        fan += .152 * noise(t, rng, 880, 2480)
        fan *= (1 + .036 * drift(t, rng, 1.5)) * edges(t, .79, .63)
        track.source(fan, start, x, y, 6.54, -48.2, 10.47, 1.27)
    for instant in (arrival - .91, arrival - .58, departure - .41, departure - .11):
        tone = bell(rng)
        at = instant + np.arange(0, len(tone), 400) / RATE
        track.source(tone, instant, np.interp(at,path.t,path.x),
                     np.interp(at,path.t,path.y), 5.76, -44.1, 9.6)
    platform(track, path)


def cycles():
    track = Track(841)
    rng = track.rng
    # Ring just before each close pass, on the bridge and beside the piers.
    warnings = {43751: 8.79, 7439: 34.41}
    for number, trip in passes(read_track("bikes")):
        if trip.t.iloc[-1] < FIRST - 1:
            continue
        start = trip.t.iloc[0]
        t = timebase(trip.t.iloc[-1] - start)
        dist = np.interp(t + start, trip.t, trip.travel)
        y = np.interp(t[::400] + start, trip.t, trip.y)
        x = np.interp(t[::400] + start, trip.t, trip.x)
        rubber = noise(t, rng, 389, 1361) + .47 * noise(t, rng, 1399, 5301)
        crank = TAU * dist / (5.18 if number % 2 else 4.57) + .13 * number
        chain = np.zeros_like(t)
        for index in np.flatnonzero(np.diff(np.floor(43 * crank / TAU))):
            u = timebase(.02)
            tick = (np.sin(TAU * 3963 * u) + .97 * noise(u, rng, 1670, 7940)) * np.exp(-437 * u)
            sum_at(chain, index, tick, rng.uniform(.51, 2.6))
        pressure = (.657 * rubber + .66 * (1 + .219 * np.cos(2 * crank)) * chain) * edges(t, .57, .71)
        track.source(pressure, start, x, y, 3.62, -48.2, 5.8, 1.37)
        if number in warnings:
            first = warnings[number]
            if first < start or first > trip.t.iloc[-1]:
                continue
            for onset in (first, first + .152):
                u = timebase(.98)
                chime = (np.sin(TAU * 2366 * u) + .76 * np.sin(TAU * 2381 * u)) * np.exp(-4.7 * u)
                chime += .56 * np.sin(TAU * 5687 * u) * np.exp(-11.7 * u)
                path = onset + u[::400] - start
                track.source(chime * edges(u, .0012, .13), onset, np.interp(path, t[::400], x),
                             np.interp(path, t[::400], y), 4.19, -48.1 if number > 9999 else -45.8, 4.8)
    track.save("bikes")


if __name__ == "__main__":
    traffic()
    trains()
    cycles()
