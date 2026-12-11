-- 80 m between Argentina or Uruguay and Europe: the days of the openings at the edges of the night window.
-- "sunset": 20 and 21 UTC from April to August, sunset here. "sunrise": 07 to 09 UTC from November to February,
-- sunrise in Europe and here. Both directions, one row per day; written to out/80m-edge-days.csv.
-- Straight from the spots, without the wrong-copy test: read the direction "heard in Europe" with that in mind.
COPY (
    SELECT CAST(ts AS DATE) AS day, dayname(ts) AS weekday,
           CASE WHEN hour(ts) IN (20, 21) THEN 'sunset' ELSE 'sunrise' END AS edge,
           CASE WHEN dx_pfx IN ('LU', 'CX') THEN 'heard in Europe' ELSE 'heard here' END AS direction,
           count(*) AS spots, count(DISTINCT dx) AS stations, count(DISTINCT de) AS skimmers,
           min(strftime(ts, '%H:%M')) AS first_utc, max(strftime(ts, '%H:%M')) AS last_utc
    FROM rbn
    WHERE band = '80m'
      AND ((dx_pfx IN ('LU', 'CX') AND de_cont = 'EU') OR (dx_cont = 'EU' AND de_pfx IN ('LU', 'CX')))
      AND ((hour(ts) IN (20, 21) AND month(ts) BETWEEN 4 AND 8)
           OR (hour(ts) BETWEEN 7 AND 9 AND month(ts) IN (11, 12, 1, 2)))
    GROUP BY ALL
    ORDER BY day, edge, direction
) TO 'out/80m-edge-days.csv' (HEADER);
