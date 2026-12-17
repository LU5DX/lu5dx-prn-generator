# Validation — contest logs

VOACAP gives the angles, but it decides poorly when a band is open on some paths. The public contest logs are a
measurement of exactly that: a contact is proof the band was open between two places at that minute.

The check is against every contact of every Argentine log of the CQ WW contest from 2005 to 2026 — 1.77 million.
The question is the share of contacts that fall in hours the model's criterion calls open.

| To | 80 m | 40 m | 20 m | 15 m | 10 m |
|---|---|---|---|---|---|
| North America | 100 % | 100 % | 100 % | 99.9 % | 99.9 % |
| Europe | 73 % | 99.6 % | 99.0 % | 99.8 % | 99.4 % |
| Japan | 0 % | 98.1 % | 100 % | 100 % | 98.0 % |
| Oceania | 92 % | 99.7 % | 100 % | 99.3 % | 89 % |
| Southern and eastern Africa | 97 % | 99.7 % | 100 % | 99.9 % | 99.5 % |

From 40 m to 10 m the criterion and the logs agree; this is where the 10 dB/Hz value comes from. On 80 m they do
not towards Europe and Japan, which is what the observed-hours rule addresses. Towards South Asia the agreement
is poor on every band, on few contacts; that is open.

The logs are read for counts only: no callsign and no log is stored. The record of how they are reduced is in
`LOGS.md`.
