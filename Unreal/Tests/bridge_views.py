"""Use the ship's native coordinate system. Negative IDs are camera marks only."""
from math import cos, sin, radians

# These are extra cameras for the viewer. Do not change the in-game stop IDs.
order = [-2, 1, 40, 39, 2, 41, 42, 0, 6, 15, 20, 25, 31]
az, el = -32.016, -7.735
distance = 34.8
dx = distance * cos(radians(el))
marks = {
    -2: dict(d=0, x=59.74-dx*cos(radians(az)), z=-dx*sin(radians(az)),
             height=18.65-distance*sin(radians(el)), ang=az, up=el, name="Komentosilta ulkoa"),
}
