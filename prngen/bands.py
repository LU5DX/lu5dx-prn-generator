"""Bands, destinations and run defaults shared by the whole package."""

# HFTA frequencies (MHz), as used by OH6BG's Elevation-Angle Analyzer.
# VOACAP covers 2 to 30 MHz, so 160 m (1.83 MHz in the Terrain Analyzer) cannot be computed.
BANDS = {
    "80m": 3.6,
    "40m": 7.1,
    "30m": 10.1,
    "20m": 14.1,
    "17m": 18.1,
    "15m": 21.2,
    "12m": 24.9,
    "10m": 28.4,
}

# The seven regions of the first runs: the destination codes the Terrain Analyzer knows and the point it uses for
# the azimuth (lat, lon). The destinations generated now are those of data/destinations.csv (destinations.py);
# these stay because the reference files are made for them.
DESTINATIONS = {
    "US": (39.8, -98.6),
    "EU": (50.0, 10.0),
    "JA": (36.0, 138.0),
    "SA": (-15.0, -60.0),
    "AS": (22.0, 78.0),
    "OC": (-25.0, 135.0),
    "AF": (0.0, 20.0),
}

# Several points per destination region, for --spread: the hop angles depend on the distance, so one point gives
# spikes where a region gives a spread. Provisional lists, chosen by us: N6BV's own points are not published.
REGION_POINTS = {
    "US": (
        (42.4, -71.1),   # Boston
        (38.9, -77.0),   # Washington
        (33.7, -84.4),   # Atlanta
        (41.9, -87.6),   # Chicago
        (32.8, -96.8),   # Dallas
        (39.7, -105.0),  # Denver
        (47.6, -122.3),  # Seattle
        (37.8, -122.4),  # San Francisco
        (34.1, -118.2),  # Los Angeles
    ),
    "EU": (
        (40.4, -3.7),    # Madrid
        (51.5, -0.1),    # London
        (48.9, 2.4),     # Paris
        (41.9, 12.5),    # Rome
        (52.5, 13.4),    # Berlin
        (59.3, 18.1),    # Stockholm
        (52.2, 21.0),    # Warsaw
        (38.0, 23.7),    # Athens
        (50.5, 30.5),    # Kyiv
        (55.8, 37.6),    # Moscow
    ),
    "JA": (
        (35.7, 139.7),   # Tokyo
        (34.7, 135.5),   # Osaka
        (43.1, 141.3),   # Sapporo
        (33.6, 130.4),   # Fukuoka
        (37.6, 127.0),   # Seoul
        (39.9, 116.4),   # Beijing
        (31.2, 121.5),   # Shanghai
    ),
    "SA": (
        (10.5, -66.9),   # Caracas
        (4.7, -74.1),    # Bogota
        (-0.2, -78.5),   # Quito
        (-12.0, -77.0),  # Lima
        (-3.1, -60.0),   # Manaus
        (-15.8, -47.9),  # Brasilia
        (-23.5, -46.6),  # Sao Paulo
        (-33.4, -70.7),  # Santiago
    ),
    "AS": (
        (24.9, 67.0),    # Karachi
        (28.6, 77.2),    # Delhi
        (19.1, 72.9),    # Mumbai
        (13.1, 80.3),    # Chennai
        (6.9, 79.9),     # Colombo
        (22.6, 88.4),    # Kolkata
        (23.8, 90.4),    # Dhaka
        (13.8, 100.5),   # Bangkok
    ),
    "OC": (
        (-31.9, 115.9),  # Perth
        (-37.8, 145.0),  # Melbourne
        (-33.9, 151.2),  # Sydney
        (-27.5, 153.0),  # Brisbane
        (-36.8, 174.8),  # Auckland
        (-41.3, 174.8),  # Wellington
        (-18.1, 178.4),  # Suva
    ),
    "AF": (
        (-33.9, 18.4),   # Cape Town
        (-26.2, 28.0),   # Johannesburg
        (-22.6, 17.1),   # Windhoek
        (-17.8, 31.0),   # Harare
        (-15.4, 28.3),   # Lusaka
        (-8.8, 13.2),    # Luanda
        (-1.3, 36.8),    # Nairobi
    ),
}

MONTHS = tuple(range(1, 13))
SSNS = (5, 25, 50, 75, 100, 150)

ANGLE_MIN = 1   # first row of the .PRN file, degrees
ANGLE_MAX = 90  # last row: every angle a mode can arrive at, so that a column adds up to 100 over all of them
FOM_MAX = 35    # the figure of merit, HFTA's and the Terrain Analyzer's, uses rows 1 to 35; so do the comparisons
