-- 80 m from Argentina and Uruguay: how far below our criterion the model is where the band is observed open.
-- For each threshold on the median SNR of the best mode VOACAP finds at 3.6 MHz (dB/Hz; the runs use 1.5 kW,
-- isotropic antennas and -145 dBW/Hz of noise at 3 MHz), per destination:
--   covered: share of the observed day-hours that fall in months and hours the model opens at that threshold;
--   open:    months and hours (of 288) the model opens;
--   unseen:  of those, the ones with nothing observed.
-- The criterion in use (some mode with REL > 0 at a required SNR of 10 dB/Hz) is the line "REL > 0"; it amounts
-- to a median SNR of about -5 to -10 dB/Hz.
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
           max(snr) AS best, max(rel) AS rel
    FROM read_csv('out/all/prn-LU-GF05/LU-*.records.csv.gz', filename = true)
    WHERE freq = 3.6
    GROUP BY ALL
),
cells AS (
    SELECT m.dest, m.month, m.utc_hour, coalesce(o.days, 0) AS days, m.best, m.rel
    FROM model m LEFT JOIN observed o USING (dest, month, utc_hour)
),
thresholds(label, snr, sort) AS (
    VALUES ('REL > 0', NULL, 0), ('10', 10, 1), ('5', 5, 2), ('0', 0, 3), ('-5', -5, 4), ('-10', -10, 5),
           ('-15', -15, 6), ('-20', -20, 7), ('-25', -25, 8), ('-30', -30, 9), ('-40', -40, 10)
),
scored AS (
    SELECT t.label, t.sort, c.dest, c.days,
           CASE WHEN t.snr IS NULL THEN c.rel > 0 ELSE c.best >= t.snr END AS open
    FROM cells c CROSS JOIN thresholds t
)
SELECT label AS threshold, dest,
       round(100.0 * coalesce(sum(days) FILTER (WHERE open), 0) / nullif(sum(days), 0)) AS covered,
       count(*) FILTER (WHERE open) AS open,
       count(*) FILTER (WHERE open AND days = 0) AS unseen
FROM scored
WHERE dest IN ('EU', 'US', 'OC', 'JA')
GROUP BY label, sort, dest
ORDER BY dest, sort;
