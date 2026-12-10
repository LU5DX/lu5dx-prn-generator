-- 80 m from Argentina and Uruguay: hours where confirmed RBN spots show the band open against hours where VOACAP
-- opens it, per destination region and UTC hour. The size of the gap the low-band rule has to close.
--
-- Observed: table openings, stations heard with prefix LU or CX; the skimmer countries stand for the region.
--   obs_days: day-hours with a confirmed spot, added over skimmer countries and years (how often, not different days).
--   obs_months: months of the year (of 12) with at least one.
-- Model: the records of a run for GF05 (prngen generate --spread --snr 10, kept under out/all).
--   voa_cells: month and sunspot-level combinations (of 72) where some mode reaches REL > 0 at 3.6 MHz.
--   voa_months: months of the year (of 12) with at least one.
-- VOACAP's hour 24 is taken as 00 UTC.
WITH regions(dest, de_pfx) AS (
    VALUES ('US', 'K'), ('US', 'VE'),
           ('JA', 'JA'), ('JA', 'HL'), ('JA', 'BY'),
           ('AS', 'VU'), ('AS', 'HS'), ('AS', 'AP'), ('AS', 'S2'), ('AS', '4S'), ('AS', '9V'), ('AS', '9M2'),
           ('OC', 'VK'), ('OC', 'ZL'), ('OC', '3D2'),
           ('AF', 'ZS'), ('AF', 'V5'), ('AF', 'C9'), ('AF', 'Z2'), ('AF', '9J'), ('AF', 'D2'), ('AF', '5Z'),
           ('SA', 'PY'), ('SA', 'CE'), ('SA', 'PJ2'), ('SA', 'PJ4'), ('SA', 'HK'), ('SA', 'P4'), ('SA', 'YV'),
           ('SA', 'OA'), ('SA', 'HC')
),
observed AS (
    SELECT coalesce(r.dest, CASE WHEN o.de_cont = 'EU' THEN 'EU' END) AS dest, o.month, o.utc_hour,
           sum(o.days) AS days
    FROM openings o LEFT JOIN regions r USING (de_pfx)
    WHERE o.dx_pfx IN ('LU', 'CX') AND o.band = '80m'
    GROUP BY ALL
    HAVING dest IS NOT NULL
),
model AS (
    SELECT regexp_extract(filename, 'LU-([A-Z]+)\.records', 1) AS dest, month, hour % 24 AS utc_hour,
           count(DISTINCT ssn) AS levels
    FROM read_csv('out/all/prn-LU-GF05/LU-*.records.csv.gz', filename = true)
    WHERE freq = 3.6 AND rel > 0
    GROUP BY ALL
),
cells AS (
    SELECT dest, month, utc_hour, coalesce(o.days, 0) AS days, coalesce(m.levels, 0) AS levels
    FROM observed o FULL JOIN model m USING (dest, month, utc_hour)
)
SELECT dest, utc_hour,
       sum(days) AS obs_days,
       count(*) FILTER (WHERE days > 0) AS obs_months,
       sum(levels) AS voa_cells,
       count(*) FILTER (WHERE levels > 0) AS voa_months
FROM cells
GROUP BY ALL
ORDER BY dest, utc_hour;
