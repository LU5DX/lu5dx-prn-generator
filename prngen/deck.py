"""Write VOACAP input decks (fixed-column cards).

Card layouts follow the sample deck shipped with voacapl (run/voacapx.dat).
One deck holds one circuit and one EXECUTE per (month, SSN), 24 UTC hours each.
"""

from dataclasses import dataclass

from .bands import BANDS, MONTHS, SSNS

MAX_FREQS = 11
ISOTROPE = "default/isotrope"


@dataclass(frozen=True)
class SystemParams:
    """VOACAP system-card values. req_snr 10 dB/Hz is the validated default (docs/METHOD.md)."""

    power_kw: float = 1.5         # transmitter power, kW
    noise_dbw: float = 145.0      # man-made noise at 3 MHz, -dBW/Hz (145 = residential)
    min_angle: float = 0.1        # minimum take-off angle, degrees
    req_rel: float = 90.0         # required reliability, percent
    req_snr: float = 10.0         # required SNR, dB/Hz (validated in docs/METHOD.md)
    mpath_power: float = 3.0      # multipath power tolerance, dB
    mpath_delay: float = 0.1      # multipath delay tolerance, ms


def _coord(value: float, width: int, pos: str, neg: str) -> str:
    return f"{abs(value):{width}.2f}{pos if value >= 0 else neg}"


def circuit_card(tx: tuple[float, float], rx: tuple[float, float]) -> str:
    return (
        "CIRCUIT   "
        + _coord(tx[0], 5, "N", "S") + _coord(tx[1], 9, "E", "W")
        + _coord(rx[0], 9, "N", "S") + _coord(rx[1], 9, "E", "W")
        + "  S     0"
    )


def system_card(p: SystemParams) -> str:
    return (
        f"SYSTEM    {p.power_kw:5.2f}{p.noise_dbw:4.0f}.{p.min_angle:5.2f}{p.req_rel:4.0f}."
        f"{p.req_snr:5.1f}{p.mpath_power:5.2f}{p.mpath_delay:5.2f}"
    )


def antenna_card(end: int, power_kw: float, design_gain: float = 0.0, name: str = ISOTROPE,
                 bearing: float = 0.0) -> str:
    """end: 1 = transmitter, 2 = receiver."""
    return f"ANTENNA   {end:5d}{end:5d}    2   30{design_gain:10.3f}[{name:<21}]{bearing:5.1f}{power_kw:10.4f}"


def frequency_card(freqs) -> str:
    freqs = list(freqs)
    if len(freqs) > MAX_FREQS:
        raise ValueError(f"VOACAP takes at most {MAX_FREQS} frequencies per run")
    if any(not 2.0 <= f <= 30.0 for f in freqs):
        raise ValueError("VOACAP frequencies must be within 2 to 30 MHz")
    freqs += [0.0] * (MAX_FREQS - len(freqs))
    return "FREQUENCY " + "".join(f"{f:5.2f}" for f in freqs)


def build_deck(tx, rx, *, label_tx="TX", label_rx="RX", freqs=None, months=MONTHS, ssns=SSNS,
               system=SystemParams(), method=25, year=2026) -> str:
    freqs = list(BANDS.values()) if freqs is None else list(freqs)
    lines = [
        "COMMENT    lu5dx-prn-generator",
        "LINEMAX      55       number of lines-per-page",
        "COEFFS    CCIR",
        "TIME          1   24    1    1",
        f"LABEL     {label_tx[:20]:<20}{label_rx[:20]:<20}",
        circuit_card(tx, rx),
        system_card(system),
        "FPROB      1.00 1.00 1.00 0.00",
        antenna_card(1, system.power_kw),
        antenna_card(2, 0.0),
        frequency_card(freqs),
        f"METHOD    {method:5d}    0",
    ]
    for month in months:
        for ssn in ssns:
            lines += [f"MONTH     {year:5d}{month:5.2f}", f"SUNSPOT   {ssn:4.0f}.", "EXECUTE"]
    lines.append("QUIT")
    return "\r\n".join(lines) + "\r\n"
