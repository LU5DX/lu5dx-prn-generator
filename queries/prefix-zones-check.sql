-- What share of the spots of 80 m and 160 m is from a country with no reliable zone in data/prefix-zones.csv,
-- and which countries those are. A zone voted by fewer than 5 callsigns is not taken as reliable: with so few,
-- one wrong copy decides. Confirmation rule only (two skimmers on the same day and band), as in calls-80-160.sql.
-- votes is how many callsigns voted for the country (empty: none).
--
-- python -m prngen.cli rbn-sql --file queries/prefix-zones-check.sql --rows 80
WITH votes AS (SELECT pfx, calls AS votes FROM read_csv('data/prefix-zones.csv', header = true)),
zones AS (SELECT pfx, zone FROM read_csv('data/prefix-zones.csv', header = true) WHERE calls >= 5),
days AS (
    SELECT band, dx, any_value(dx_pfx) AS pfx, CAST(ts AS DATE) AS day, count(*) AS spots
    FROM rbn
    WHERE band IN ('80m', '160m') AND dx IS NOT NULL AND de IS NOT NULL
    GROUP BY band, dx, day
    HAVING min(de) <> max(de)
),
by_country AS (
    SELECT d.band, d.pfx, z.zone, v.votes, sum(d.spots) AS spots, count(DISTINCT d.dx) AS calls
    FROM days d LEFT JOIN zones z USING (pfx) LEFT JOIN votes v USING (pfx)
    GROUP BY ALL
)
SELECT band,
       CASE WHEN grouping(pfx) = 1 THEN '(all)' ELSE coalesce(pfx, '(none)') END AS country,
       sum(spots) AS spots,
       sum(spots) FILTER (WHERE zone IS NULL) AS spots_no_zone,
       round(100.0 * coalesce(sum(spots) FILTER (WHERE zone IS NULL), 0) / sum(spots), 2) AS pct_no_zone,
       count(*) FILTER (WHERE zone IS NULL) AS countries_no_zone,
       sum(calls) FILTER (WHERE zone IS NULL) AS calls_no_zone,
       CASE WHEN grouping(pfx) = 0 THEN CAST(max(votes) AS INT) END AS votes
FROM by_country
GROUP BY GROUPING SETS ((band), (band, pfx))
HAVING grouping(pfx) = 1 OR sum(spots) FILTER (WHERE zone IS NULL) > 0
QUALIFY row_number() OVER (PARTITION BY band ORDER BY grouping(pfx) DESC, sum(spots) DESC) <= 31
ORDER BY band, grouping(pfx) DESC, spots DESC
