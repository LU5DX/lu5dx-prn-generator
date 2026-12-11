-- How many different callsigns are heard on 80 m and 160 m, by country, and how many of them could be placed
-- more finely than by country without a callbook:
--   by_callsign: countries where the callsign itself gives the region (the digit in Japan, China, Canada,
--                Australia, Brazil, Chile, Indonesia and Russia; the first letter of the suffix in Argentina).
--                A Japanese callsign on the air from another call area (JA1xxx/3) is placed by the digit after
--                the stroke.
--   usa:         callsigns of the United States, to be looked up in the public licence database for the state
--   with_stroke: callsigns with a stroke (portable, another country or call area): not placed by either
--   country_only: the rest
--
-- The table of openings keeps no callsign, so this goes back to the archive. Only the confirmation rule is
-- applied (two different skimmers on the same day and band), not the test for wrong copies: the counts of
-- callsigns are too high by the wrong copies that repeat. calls_3days (heard on three days or more) and the
-- shares of spots are less affected.
--
-- python -m prngen.cli rbn-sql --file queries/calls-80-160.sql --rows 100
WITH days AS (
    SELECT band, dx, any_value(dx_pfx) AS pfx, CAST(ts AS DATE) AS day, count(*) AS spots
    FROM rbn
    WHERE band IN ('80m', '160m') AND dx IS NOT NULL AND de IS NOT NULL
    GROUP BY band, dx, day
    HAVING min(de) <> max(de)
),
calls AS (
    SELECT band, dx, any_value(pfx) AS pfx, count(*) AS days, sum(spots) AS spots
    FROM days GROUP BY band, dx
),
classed AS (
    SELECT *, CASE
        WHEN pfx = 'JA' AND regexp_matches(dx, '^([A-Z]{1,2}|[0-9][A-Z])[0-9]+[A-Z]+/[0-9]$') THEN 'callsign'
        WHEN contains(dx, '/') THEN 'stroke'
        WHEN pfx = 'K' THEN 'usa'
        WHEN pfx IN ('JA', 'BY', 'VE', 'VK', 'PY', 'CE', 'YB', 'UA', 'UA9', 'LU')
             AND regexp_matches(dx, '^([A-Z]{1,2}|[0-9][A-Z])[0-9]+[A-Z]+$') THEN 'callsign'
        ELSE 'country' END AS how
    FROM calls
)
SELECT band, coalesce(pfx, '(all)') AS country,
       count(*) AS calls,
       count(*) FILTER (WHERE days >= 3) AS calls_3days,
       count(*) FILTER (WHERE how = 'callsign') AS by_callsign,
       count(*) FILTER (WHERE how = 'usa') AS usa,
       count(*) FILTER (WHERE how = 'stroke') AS with_stroke,
       count(*) FILTER (WHERE how = 'country') AS country_only,
       sum(spots) AS spots,
       round(100.0 * coalesce(sum(spots) FILTER (WHERE how IN ('callsign', 'usa')), 0) / sum(spots), 1) AS pct_spots_placed
FROM classed
GROUP BY GROUPING SETS ((band, pfx), (band))
QUALIFY row_number() OVER (PARTITION BY band ORDER BY count(*) DESC) <= 41
     OR pfx IN ('LU', 'CX', 'CE', 'PY', 'VK', 'YB')  -- shown even when they are not among the first
ORDER BY band, calls DESC
