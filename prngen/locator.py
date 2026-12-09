"""Maidenhead locator to latitude and longitude (centre of the square)."""


def locator_to_latlon(locator: str) -> tuple[float, float]:
    loc = locator.strip()
    if len(loc) not in (4, 6):
        raise ValueError(f"locator must have 4 or 6 characters: {locator!r}")
    loc = loc[:2].upper() + loc[2:4] + loc[4:].lower()
    try:
        lon = (ord(loc[0]) - 65) * 20 - 180 + int(loc[2]) * 2
        lat = (ord(loc[1]) - 65) * 10 - 90 + int(loc[3])
        if not ("A" <= loc[0] <= "R" and "A" <= loc[1] <= "R"):
            raise ValueError
        if len(loc) == 6:
            if not ("a" <= loc[4] <= "x" and "a" <= loc[5] <= "x"):
                raise ValueError
            lon += (ord(loc[4]) - 97) / 12 + 1 / 24
            lat += (ord(loc[5]) - 97) / 24 + 1 / 48
        else:
            lon += 1.0
            lat += 0.5
    except ValueError:
        raise ValueError(f"not a Maidenhead locator: {locator!r}") from None
    return lat, lon
