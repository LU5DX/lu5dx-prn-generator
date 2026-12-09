-- Argentine and Uruguayan stations heard in Japan on 160 m and 80 m: how many spots survive the confirmation rule.
-- Rule: a callsign counts as real on a band on a given UTC day when at least two different skimmers, anywhere in
-- the network, spotted it that day on that band. A wrongly decoded callsign rarely repeats on a second receiver.
WITH real_calls AS (
    SELECT dx, band, CAST(ts AS DATE) AS day
    FROM rbn
    WHERE dx_pfx IN ('LU', 'CX') AND band IN ('160m', '80m')
    GROUP BY ALL
    HAVING count(DISTINCT de) >= 2
)
SELECT r.band,
       count(*) AS spots,
       count(c.dx) AS confirmed,
       count(*) - count(c.dx) AS unconfirmed,
       count(DISTINCT CAST(r.ts AS DATE)) FILTER (WHERE c.dx IS NOT NULL) AS confirmed_days,
       count(DISTINCT month(r.ts)) FILTER (WHERE c.dx IS NOT NULL) AS confirmed_months
FROM rbn r
LEFT JOIN real_calls c ON c.dx = r.dx AND c.band = r.band AND c.day = CAST(r.ts AS DATE)
WHERE r.dx_pfx IN ('LU', 'CX') AND r.de_pfx = 'JA' AND r.band IN ('160m', '80m')
GROUP BY ALL
ORDER BY r.band;
