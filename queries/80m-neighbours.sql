-- 80 m: for a few callsigns with an Argentine prefix that Europe hears in the afternoon here and that the
-- wrong-copy test does not catch, which other callsigns were spotted within 0.3 kHz and 10 minutes of them.
-- The neighbour that keeps turning up is the likely original; "dist" is the number of characters that differ.
WITH x AS (
    SELECT dx, freq, ts, CAST(ts AS DATE) AS day
    FROM rbn
    WHERE band = '80m' AND de_cont = 'EU'
      AND dx IN ('AY7RR', 'AY5VA', 'L7C', 'L9A', 'L7R', 'L1ECG', 'LO2T', 'AY7LM', 'L5YM', 'L3A')
),
y AS (
    SELECT dx, freq, ts, CAST(ts AS DATE) AS day
    FROM rbn
    WHERE band = '80m' AND CAST(ts AS DATE) IN (SELECT day FROM x)
),
pairs AS (
    SELECT x.dx, y.dx AS neighbour, count(DISTINCT x.day) AS days, count(*) AS pairs,
           levenshtein(x.dx, y.dx) AS dist
    FROM x JOIN y ON y.day = x.day AND y.dx <> x.dx
                 AND abs(y.freq - x.freq) <= 0.3 AND abs(epoch(y.ts) - epoch(x.ts)) <= 600
    GROUP BY x.dx, y.dx
)
SELECT * FROM pairs
QUALIFY row_number() OVER (PARTITION BY dx ORDER BY days DESC, pairs DESC) <= 3
ORDER BY dx, days DESC;
