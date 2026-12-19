"""Use the ship's native coordinate system. Negative IDs are camera marks only."""
from math import cos, sin, radians

# These are extra cameras for the viewer. Do not change the in-game stop IDs.
order = [-2, 1, -3, -4, 0, 6, 15, 20, 25, 31]
az, el = -32.016, -7.735
distance = 34.8
dx = distance * cos(radians(el))
marks = {
    -2: dict(d=0, x=59.74-dx*cos(radians(az)), z=-dx*sin(radians(az)),
             height=18.65-distance*sin(radians(el)), ang=az, up=el, name="Komentosilta ulkoa"),
    -3: dict(d=0, x=60.16, z=3.35, ang=91.1, up=-5.3, name="Paapuurin siltasiipi"),
    -4: dict(d=0, x=64.98, z=1.18, ang=203.1, up=-9.2, name="Ruorihuone"),
}
