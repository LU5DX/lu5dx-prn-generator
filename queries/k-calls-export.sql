-- The callsigns of the United States heard on 80 m and 160 m, written to out/k-calls-80-160.csv (which git
-- ignores) to be looked up in the licence database of the FCC for the state. One row per band and callsign: on
-- how many days, with how many spots, and the first and last day, which say whose callsign it was when a
-- callsign has had more than one holder. Same confirmation rule as queries/calls-80-160.sql (two different
-- skimmers on the same day and band); the test for wrong copies is not applied.
--
-- python -m prngen.cli rbn-sql --file queries/k-calls-export.sql
COPY (
    WITH days AS (
        SELECT band, dx, CAST(ts AS DATE) AS day, count(*) AS spots
        FROM rbn
        WHERE band IN ('80m', '160m') AND dx_pfx = 'K' AND dx IS NOT NULL AND de IS NOT NULL
        GROUP BY band, dx, day
        HAVING min(de) <> max(de)
    )
    SELECT band, dx, count(*) AS days, sum(spots) AS spots, min(day) AS first_day, max(day) AS last_day
    FROM days GROUP BY band, dx ORDER BY band, dx
) TO 'out/k-calls-80-160.csv' (HEADER, DELIMITER ',')
