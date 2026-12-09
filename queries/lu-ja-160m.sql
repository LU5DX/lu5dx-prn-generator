-- Every 160 m spot of an Argentine or Uruguayan station by a Japanese skimmer, with how many different skimmers
-- anywhere heard that callsign on 160 m that day (1 = nobody else: unconfirmed).
WITH heard AS (
    SELECT dx, CAST(ts AS DATE) AS day, count(DISTINCT de) AS skimmers_that_day
    FROM rbn
    WHERE dx_pfx IN ('LU', 'CX') AND band = '160m'
    GROUP BY ALL
)
SELECT r.ts, r.dx, r.de, r.freq, r.db, h.skimmers_that_day
FROM rbn r
JOIN heard h ON h.dx = r.dx AND h.day = CAST(r.ts AS DATE)
WHERE r.dx_pfx IN ('LU', 'CX') AND r.de_pfx = 'JA' AND r.band = '160m'
ORDER BY r.ts;
