-- The same table as queries/places-size.sql with the 24 UTC hours folded into one row: one row per side, band,
-- place, destination, month and sunspot level, the hours kept as a mask. Counted with every hour, and keeping
-- only the hours seen on 2 and on 3 days or more (a row stays while it has one such hour).
--
-- python -m prngen.cli rbn-sql --file queries/places-size-compact.sql
WITH p AS (
    SELECT * FROM read_parquet('out/rbn-places.parquet') WHERE dest IS NOT NULL AND dest <> ''
), t AS (
    SELECT p.side, p.band, p.place, p.dest, p.month, p.utc_hour, l.level, sum(p.days) AS days
    FROM p JOIN read_csv('data/ssn-levels.csv') l ON l.year = p.year AND l.month = p.month
    GROUP BY ALL
), m AS (
    SELECT side, band, place, dest, month, level, max(days) AS best
    FROM t GROUP BY ALL
)
SELECT band, side, count(*) AS rows_all,
       count(*) FILTER (WHERE best >= 2) AS rows_2_days,
       count(*) FILTER (WHERE best >= 3) AS rows_3_days
FROM m GROUP BY ALL ORDER BY ALL
