-- 80 m from Argentina and Uruguay: where the sun is at each end when the band is observed open.
-- For every month and UTC hour of the table openings, the elevation of the sun is worked out at the origin
-- (34.6 S, 58.4 W) and at a point that stands for the country of the skimmer, for the 15th of the month at half
-- past the hour. Each end is then classed as night (sun more than 12 degrees below the horizon), twilight
-- (12 to 0 below), low (0 to 10 above) or high (more than 10 above), and the day-hours are added per pair of
-- classes. Hours are measured against the sun, not in UTC, so the result does not depend on where the origin is.
-- Declination from the day of the year alone, no equation of time: good to a few degrees.
WITH places(de_pfx, dest, lat, lon) AS (
    VALUES ('K', 'NA', 39.0, -80.0), ('VE', 'NA', 45.0, -76.0),
           ('DL', 'EU', 51.0, 10.0), ('SM', 'EU', 59.0, 16.0), ('OH', 'EU', 62.0, 25.0), ('TF', 'EU', 64.0, -22.0),
           ('G', 'EU', 52.0, -1.5), ('ES', 'EU', 59.0, 25.0), ('UA', 'EU', 56.0, 38.0), ('OE', 'EU', 48.0, 15.0),
           ('HA', 'EU', 47.0, 19.5), ('GW', 'EU', 52.0, -3.5), ('F', 'EU', 47.0, 2.5), ('S5', 'EU', 46.0, 15.0),
           ('HB', 'EU', 47.0, 8.0), ('OK', 'EU', 50.0, 15.0), ('ON', 'EU', 50.8, 4.5), ('EA', 'EU', 40.0, -4.0),
           ('I', 'EU', 43.0, 12.0), ('LZ', 'EU', 42.7, 25.0), ('LA', 'EU', 60.0, 10.0), ('EI', 'EU', 53.0, -8.0),
           ('SV', 'EU', 38.0, 23.7), ('GM', 'EU', 56.5, -4.0), ('CT', 'EU', 39.5, -8.5), ('PA', 'EU', 52.2, 5.5),
           ('JA', 'JA', 36.0, 138.0), ('BY', 'JA', 32.0, 119.0), ('HL', 'JA', 37.0, 127.5),
           ('ZL', 'OC', -41.0, 174.0), ('VK', 'OC', -34.0, 148.0), ('KH6', 'OC', 21.0, -157.5),
           ('V5', 'AF', -22.5, 17.0), ('ZS', 'AF', -29.0, 25.0), ('EA8', 'AF', 28.0, -15.5), ('3B8', 'AF', -20.2, 57.5)
),
cells AS (
    SELECT p.dest, o.year, o.days,
           -23.44 * cos(2 * pi() * ((o.month - 1) * 30.4 + 25) / 365.0) AS decl,
           15 * (o.utc_hour + 0.5 - 12) AS ha, p.lat, p.lon
    FROM openings o JOIN places p USING (de_pfx)
    WHERE o.dx_pfx IN ('LU', 'CX') AND o.band = '80m'
),
sun AS (
    SELECT dest, year, days,
           degrees(asin(sin(radians(-34.6)) * sin(radians(decl))
                        + cos(radians(-34.6)) * cos(radians(decl)) * cos(radians(ha - 58.4)))) AS here,
           degrees(asin(sin(radians(lat)) * sin(radians(decl))
                        + cos(radians(lat)) * cos(radians(decl)) * cos(radians(ha + lon)))) AS there
    FROM cells
),
classed AS (
    SELECT dest, year, days,
           CASE WHEN here < -12 THEN '1 night' WHEN here < 0 THEN '2 twilight'
                WHEN here < 10 THEN '3 low' ELSE '4 high' END AS sun_here,
           CASE WHEN there < -12 THEN '1 night' WHEN there < 0 THEN '2 twilight'
                WHEN there < 10 THEN '3 low' ELSE '4 high' END AS sun_there
    FROM sun
)
SELECT sun_here, sun_there,
       sum(days) AS day_hours,
       round(100.0 * sum(days) / sum(sum(days)) OVER (), 1) AS percent,
       sum(days) FILTER (WHERE dest = 'EU') AS eu,
       sum(days) FILTER (WHERE dest = 'NA') AS na,
       sum(days) FILTER (WHERE dest = 'JA') AS ja,
       sum(days) FILTER (WHERE dest = 'OC') AS oc,
       sum(days) FILTER (WHERE dest = 'AF') AS af
FROM classed
GROUP BY ALL
ORDER BY sun_here, sun_there;
