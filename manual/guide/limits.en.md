# What to believe (limits)

The numbers are VOACAP's. The tool runs the real VOACAP model point to point, so the file is as good as that
model — and no better. What matters in practice:

**The angles are the model's.** VOACAP decides at what angle the signal arrives. Everything measured on the air
says *when* a band opens, never *at what angle*; no part of this has been compared with measured arrival angles.

**The required SNR decides openness.** The default is 10 dB/Hz, the value the contest logs support; it is the same
value the published batch files were made with. A higher value, such as 24 dB, makes the low bands read closed on
long paths that are worked every season.

The published batch files are a starting point made with a different method: six SSN levels, points averaged per
zone and the 80 m rule. The app computes point to point with eight levels, so its files are not the same as the
published ones.

**The antennas are isotropic.** Both ends use 0 dBi, so the statistics carry no antenna pattern. That is
deliberate: the file must not favour one antenna, because you then feed it to your own.

**Short path only.** Long-path openings are computed as if they were short path and get the short-path angles.

**A column says nothing about how often the band opens.** It is the distribution of angles *when* it is open. A
path open one hour a year and one open every night can have the same column.

The full list of known limits, and where each number comes from, is in the *Technical background*.
