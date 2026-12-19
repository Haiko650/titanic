"""Use the ship's native coordinate system. Negative IDs are camera marks only."""
from math import cos, sin, radians

# These are extra cameras for the viewer. Do not change the in-game stop IDs.
order = [-2, 1, 40, 39, 2, 41, 42, 0, 6, 15, 20, 25, 31, -3, -4, -5]
az, el = -32.016, -7.735
distance = 34.8
dx = distance * cos(radians(el))
marks = {
    -3: dict(d=2, x=173.08, z=-10.28, ang=-77, up=-4, name="Ikkunapöytä"),
    -4: dict(d=1, x=108.5, z=6.5, ang=112, up=-3, name="Luku- ja kirjoitussali"),
    -5: dict(d=0, x=79.8, z=.12, ang=175, up=84, name="Radiohuoneen kattoikkuna"),
    -2: dict(d=0, x=59.74-dx*cos(radians(az)), z=-dx*sin(radians(az)),
             height=18.65-distance*sin(radians(el)), ang=az, up=el, name="Komentosilta ulkoa"),
}
