-- How large would the table of observed hours by place be? One row per side, band, place, destination, month,
-- UTC hour and sunspot level, with the days added over the years. Counted with every hour, and keeping only
-- the hours seen on 2 and on 3 days or more. no_level: rows of months missing from data/ssn-levels.csv.
--
-- python -m prngen.cli rbn-sql --file queries/places-size.sql
WITH p AS (
    SELECT * FROM read_parquet('out/rbn-places.parquet') WHERE dest IS NOT NULL AND dest <> ''
), t AS (
    SELECT p.side, p.band, p.place, p.dest, p.month, p.utc_hour, l.level, sum(p.days) AS days
    FROM p LEFT JOIN read_csv('data/ssn-levels.csv') l ON l.year = p.year AND l.month = p.month
    GROUP BY ALL
)
SELECT band, side, count(*) AS rows_all,
       count(*) FILTER (WHERE days >= 2) AS rows_2_days,
       count(*) FILTER (WHERE days >= 3) AS rows_3_days,
       count(DISTINCT place) AS places, count(DISTINCT dest) AS destinations,
       count(*) FILTER (WHERE level IS NULL) AS no_level
FROM t GROUP BY ALL ORDER BY ALL
