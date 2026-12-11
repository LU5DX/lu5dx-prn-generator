-- From country prefix to CQ zone, out of the CQ WW public logs: `prngen log-zones` writes the zone each station
-- worked gave (out/call-zones.csv); the archive says which country prefix each of those callsigns has; the zone
-- of a prefix is the one most of its callsigns gave. Written to data/prefix-zones.csv: prefix, zone, how many
-- callsigns voted and what share of them gave that zone. No callsign is kept.
-- A low share marks a country that spans several zones (the United States, Canada, Russia, China, Australia):
-- those are placed by their own list of destinations (data/country-destinations.csv), not by this table.
--
-- python -m prngen.cli rbn-sql --file queries/prefix-zones.sql
COPY (
    WITH given AS (
        SELECT "call" AS dx, zone, qsos,
               row_number() OVER (PARTITION BY "call" ORDER BY qsos DESC, zone) AS place
        FROM read_csv('out/call-zones.csv', header = true)
    ),
    countries AS (
        SELECT dx, any_value(dx_pfx) AS pfx FROM rbn WHERE dx IS NOT NULL AND dx_pfx IS NOT NULL GROUP BY dx
    ),
    votes AS (
        SELECT c.pfx, g.zone, count(*) AS calls
        FROM given g JOIN countries c USING (dx)
        WHERE g.place = 1
        GROUP BY ALL
    )
    SELECT pfx, zone, sum(calls) OVER (PARTITION BY pfx) AS calls,
           round(calls / sum(calls) OVER (PARTITION BY pfx), 3) AS share
    FROM votes
    QUALIFY row_number() OVER (PARTITION BY pfx ORDER BY calls DESC, zone) = 1
    ORDER BY pfx
) TO 'data/prefix-zones.csv' (HEADER, DELIMITER ',')
