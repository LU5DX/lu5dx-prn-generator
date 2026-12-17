# Prediction parameters

Four groups of settings decide the run. Each is a set of checkboxes or fields in the sidebar.

**Solar cycle (SSN).** The sunspot number sets the state of the ionosphere. The tool offers eight levels —
5, 20, 40, 60, 80, 100, 120, 150 — and you tick the ones you want. Tick several and every level is computed and
added into the same file, which is how you cover a whole cycle or the part you expect while you are active.
**All** and **None** tick or clear the whole row.

**Months.** The twelve calendar months, the same way: tick the months of the season or the expedition. All twelve
is the default and gives the yearly picture.

**Bands.** 80, 40, 30, 20, 17, 15, 12 and 10 m. Untick a band and its column is simply not computed.

**System.** Power in kW and the required SNR in dB/Hz. These are the two ends of the link the model assumes; the
defaults are 1.5 kW and 10 dB/Hz. The required SNR decides when a band counts as open — see *What to believe* for
the one place this matters most.

Every combination of a checked month and a checked sunspot level becomes one run of the model, so a full sweep is
many runs. It is all computed locally and takes a few seconds.

<figure markdown="span">
  ![The sidebar with the solar-cycle, months, bands and system controls](../assets/screenshots/sidebar.png)
  <figcaption>The prediction settings.</figcaption>
</figure>
