-- 80 m, callsigns with an Argentine or Uruguayan prefix heard in Europe: which spots are not what they seem.
-- Three tests, applied in this order to each callsign and UTC day:
--   cut:      that day another, longer callsign ending in this one was spotted on the band within 0.5 kHz
--             (ES5/LU1FAM copied as LU1FAM, DL3KWF copied as L3KWF). The spot is a truncated copy.
--   daylight: not cut, but heard outside South America with the sun more than 10 degrees up at 34.6 S, 58.4 W.
--             Not possible on 80 m from here: a wrongly copied or non-existent callsign, or a station elsewhere.
--   clean:    neither.
-- Wrongly copied callsigns repeat for years on many skimmers, so the two-skimmer confirmation rule does not stop
-- them. Sun elevation from date and time alone (no equation of time); the 10-degree margin covers the error.
WITH band AS (
    SELECT dx, dx_pfx, de_cont, freq, ts, CAST(ts AS DATE) AS day
    FROM rbn
    WHERE band = '80m'
),
ours AS (
    SELECT *, hour(ts) AS utc_hour,
           degrees(asin(sin(radians(-34.6)) * sin(radians(decl))
                        + cos(radians(-34.6)) * cos(radians(decl))
                          * cos(radians(15 * (hour(ts) + minute(ts) / 60.0 - 12) - 58.4)))) AS sun
    FROM (SELECT *, -23.44 * cos(2 * pi() * (dayofyear(ts) + 10) / 365.0) AS decl
          FROM band WHERE dx_pfx IN ('LU', 'CX'))
),
our_days AS (
    SELECT dx, day, min(freq) AS f_lo, max(freq) AS f_hi,
           bool_or(sun > 10 AND de_cont <> 'SA') AS daylight
    FROM ours GROUP BY ALL
),
others AS (
    SELECT DISTINCT day, dx AS longer, round(freq, 1) AS freq
    FROM band
    WHERE day IN (SELECT day FROM our_days)
),
cut AS (
    SELECT DISTINCT d.dx, d.day
    FROM our_days d JOIN others o
      ON o.day = d.day AND length(o.longer) > length(d.dx) AND ends_with(o.longer, d.dx)
     AND o.freq BETWEEN d.f_lo - 0.5 AND d.f_hi + 0.5
),
verdict AS (
    SELECT d.dx, d.day,
           CASE WHEN c.dx IS NOT NULL THEN 'cut' WHEN d.daylight THEN 'daylight' ELSE 'clean' END AS class
    FROM our_days d LEFT JOIN cut c USING (dx, day)
)
SELECT s.utc_hour,
       count(*) FILTER (WHERE v.class = 'cut') AS cut_spots,
       count(*) FILTER (WHERE v.class = 'daylight') AS daylight_spots,
       count(*) FILTER (WHERE v.class = 'clean') AS clean_spots,
       count(DISTINCT s.dx) FILTER (WHERE v.class = 'cut') AS cut_calls,
       count(DISTINCT s.dx) FILTER (WHERE v.class = 'daylight') AS daylight_calls,
       count(DISTINCT s.dx) FILTER (WHERE v.class = 'clean') AS clean_calls
FROM ours s JOIN verdict v USING (dx, day)
WHERE s.de_cont = 'EU'
GROUP BY ALL
ORDER BY s.utc_hour;
