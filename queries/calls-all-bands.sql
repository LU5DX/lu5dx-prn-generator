-- How many different callsigns the archive holds, band by band and in all:
--   raw:        every different callsign spotted, wrong copies and all
--   confirmed:  spotted by two different skimmers on the same day and band, at least once
--   three_days: confirmed on three days or more on that band
-- The row (all) counts each callsign once, whatever the number of bands it was heard on. The test for wrong
-- copies is not applied here, so even "confirmed" is too high by the wrong copies that repeat.
--
-- python -m prngen.cli rbn-sql --file queries/calls-all-bands.sql
WITH days AS (
    SELECT band, dx, CAST(ts AS DATE) AS day, count(*) AS spots, min(de) <> max(de) AS two
    FROM rbn
    WHERE band IS NOT NULL AND dx IS NOT NULL AND de IS NOT NULL
    GROUP BY band, dx, day
),
calls AS (
    SELECT band, dx, count(*) FILTER (WHERE two) AS days, sum(spots) AS spots,
           coalesce(sum(spots) FILTER (WHERE two), 0) AS spots_confirmed
    FROM days GROUP BY band, dx
)
SELECT coalesce(band, '(all)') AS band,
       count(DISTINCT dx) AS raw,
       count(DISTINCT dx) FILTER (WHERE days >= 1) AS confirmed,
       count(DISTINCT dx) FILTER (WHERE days >= 3) AS three_days,
       sum(spots) AS spots,
       round(100.0 * sum(spots_confirmed) / sum(spots), 1) AS pct_spots_confirmed
FROM calls
GROUP BY GROUPING SETS ((band), ())
ORDER BY grouping(band), try_cast(replace(band, 'm', '') AS INT) DESC
