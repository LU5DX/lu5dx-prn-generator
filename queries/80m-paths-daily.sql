-- 80 m: one row per path and UTC day, for crossing with the daily geomagnetic and solar indices.
-- A path is a set of countries of the stations heard and a set of countries of the skimmers. A day is listed for
-- a path when some skimmer of that set reported anything on 80 m that day (so it was listening); "spots" is how
-- many spots of the path it had, 0 if none. Written to out/80m-paths-daily.parquet.
COPY (
    WITH sets(path, dx_list, de_list) AS (
        VALUES
            ('north of 59 N to Oceania', ['OH', 'SM', 'LA', 'ES'], ['VK', 'ZL']),
            ('European Russia to Oceania', ['UA'], ['VK', 'ZL']),
            ('central Europe to Oceania', ['DL', 'OK', 'HA', 'SP'], ['VK', 'ZL']),
            ('Iberia and Canaries to Oceania', ['EA', 'CT', 'EA8'], ['VK', 'ZL']),
            ('Japan to the River Plate', ['JA'], ['CX', 'LU', 'PY']),
            ('River Plate to Japan', ['LU', 'CX', 'PY'], ['JA']),
            ('central Europe to North America', ['DL', 'OK', 'HA', 'SP'], ['K', 'VE']),
            ('north of 59 N to North America', ['OH', 'SM', 'LA', 'ES'], ['K', 'VE']),
            ('Iberia to South America', ['EA', 'CT', 'EA8'], ['PY', 'LU', 'CX']),
            ('River Plate to North America', ['LU', 'CX'], ['K', 'VE']),
            ('River Plate to Europe', ['LU', 'CX'], ['DL', 'G', 'F', 'EA', 'I', 'OK', 'HA'])
    ),
    paths AS (
        SELECT path, dx_pfx, unnest(de_list) AS de_pfx
        FROM (SELECT path, unnest(dx_list) AS dx_pfx, de_list FROM sets)
    ),
    daily AS (
        SELECT CAST(ts AS DATE) AS day, dx_pfx, de_pfx, count(*) AS n
        FROM rbn
        WHERE band = '80m' AND de_pfx IN (SELECT de_pfx FROM paths)
        GROUP BY ALL
    ),
    listening AS (
        SELECT DISTINCT p.path, d.day
        FROM daily d JOIN (SELECT DISTINCT path, de_pfx FROM paths) p USING (de_pfx)
    ),
    heard AS (
        SELECT p.path, d.day, sum(d.n) AS spots
        FROM daily d JOIN paths p USING (dx_pfx, de_pfx)
        GROUP BY ALL
    )
    SELECT l.path, l.day, coalesce(h.spots, 0) AS spots
    FROM listening l LEFT JOIN heard h USING (path, day)
    ORDER BY l.path, l.day
) TO 'out/80m-paths-daily.parquet' (FORMAT parquet);
