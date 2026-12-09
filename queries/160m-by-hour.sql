-- 160 m from Argentina and Uruguay: when it opens, and towards where.
-- Each cell adds, over the skimmer countries of that continent and over all the years, the days on which a
-- confirmed spot fell in that UTC hour. It is a measure of how often, not a count of different days.
SELECT utc_hour,
       sum(days) FILTER (WHERE de_cont = 'NA') AS north_america,
       sum(days) FILTER (WHERE de_cont = 'EU') AS europe,
       sum(days) FILTER (WHERE de_cont = 'SA') AS south_america,
       sum(days) FILTER (WHERE de_cont = 'AF') AS africa,
       sum(days) FILTER (WHERE de_cont = 'AS') AS asia,
       sum(days) FILTER (WHERE de_cont = 'OC') AS oceania
FROM openings
WHERE dx_pfx IN ('LU', 'CX') AND band = '160m'
GROUP BY ALL
ORDER BY utc_hour;
