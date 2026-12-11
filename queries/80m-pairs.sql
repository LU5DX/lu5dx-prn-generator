-- How far apart can two places be and still share the hours 80 m opens? For every pair of 4-character squares
-- with skimmers, the months and UTC hours in which each hears another continent are compared, by how far apart
-- the two squares are and in which direction (east-west changes the hours of the sun, north-south much less).
--
-- A month and hour counts for a square when stations of that continent were heard there on 3 days or more,
-- added over the years. Only squares with 50 such months and hours towards the continent take part.
--   shared_of_smaller: of the months and hours of the square with fewer, the share the other has too. Not
--                      lowered when one skimmer was simply on the air less.
--   jaccard:           shared over the months and hours of either. Lowered by unequal activity.
--
-- python -m prngen.cli rbn-sql --file queries/80m-pairs.sql
WITH cells AS (
    SELECT de_grid AS g, dx_cont AS c, month, utc_hour
    FROM openings_grid
    WHERE band = '80m' AND regexp_matches(de_grid, '^[A-R]{2}[0-9]{2}$') AND dx_cont <> de_cont
    GROUP BY ALL
    HAVING sum(days) >= 3
),
sizes AS (
    SELECT g, c, count(*) AS n,
           (ascii(substr(g, 1, 1)) - 65) * 20 - 180 + CAST(substr(g, 3, 1) AS INT) * 2 + 1 AS lon,
           (ascii(substr(g, 2, 1)) - 65) * 10 - 90 + CAST(substr(g, 4, 1) AS INT) + 0.5 AS lat
    FROM cells GROUP BY g, c HAVING count(*) >= 50
),
shared AS (
    SELECT x.g AS g1, y.g AS g2, c, count(*) AS common
    FROM cells x JOIN cells y USING (c, month, utc_hour)
    WHERE x.g < y.g
    GROUP BY ALL
),
pairs AS (
    SELECT a.g AS g1, b.g AS g2, a.c AS c, a.n AS n1, b.n AS n2, coalesce(s.common, 0) AS common,
           2 * 6371 * asin(sqrt(least(1, pow(sin(radians(b.lat - a.lat) / 2), 2)
               + cos(radians(a.lat)) * cos(radians(b.lat)) * pow(sin(radians(b.lon - a.lon) / 2), 2)))) AS km,
           abs(b.lat - a.lat) * 111 AS km_ns,
           abs(b.lon - a.lon) * 111 * cos(radians((a.lat + b.lat) / 2)) AS km_ew
    FROM sizes a JOIN sizes b USING (c)
    LEFT JOIN shared s ON s.g1 = a.g AND s.g2 = b.g AND s.c = a.c
    WHERE a.g < b.g
)
SELECT CASE WHEN km < 250 THEN '1: under 250 km' WHEN km < 500 THEN '2: 250 to 500' WHEN km < 1000 THEN '3: 500 to 1000'
            WHEN km < 2000 THEN '4: 1000 to 2000' ELSE '5: 2000 to 4000' END AS apart,
       CASE WHEN km_ew >= km_ns THEN 'east-west' ELSE 'north-south' END AS direction,
       count(*) AS pairs,
       round(100 * median(common / least(n1, n2)), 0) AS shared_of_smaller,
       round(100 * quantile_cont(common / least(n1, n2), 0.25), 0) AS quarter_below,
       round(100 * median(common / (n1 + n2 - common)), 0) AS jaccard,
       round(median(least(n1, n2)), 0) AS hours_of_smaller
FROM pairs
WHERE km < 4000
GROUP BY ALL
ORDER BY 1, 2
