# Getting started

Open the tool at <https://lu5dx.github.io/lu5dx-prn-generator/>. There is nothing to install and nothing to upload.
The whole engine runs in your browser.

<figure markdown="span">
  ![The whole tool: the planisphere on the right, the settings on the left, and the Generate button in the header](../assets/screenshots/overview.png)
  <figcaption>The tool with an origin and two destinations set.</figcaption>
</figure>

The flow is three steps:

1. **Set the origin.** Click the map once where the station is. A orange pin appears, and the sidebar shows it as
   **TX**. The default name is your callsign; click the chip or the pin to rename it.
2. **Add destinations.** Click again, once per place you want to work. Each one gets a blue pin and shows as **RX**.
   There is no limit to how many. Right-click a pin — or its × — to remove it; to move the origin, remove it and
   click again.
3. **Generate.** Press **Generate .PRN** in the header. The button fills as it works, with the percentage to its
   right. When it finishes it downloads a ZIP with one `.PRN` per destination and shows **Done: N destinations,
   ZIP downloaded.**

Before the first run, look at the sidebar and set the prediction the way you want it: which sunspot levels, which
months, which bands, and the system. The next pages go through each.

The files come out named `origin-to-destination.PRN`, for example `LU5DX-to-CQ14.PRN`. What goes into the
destination name you decide on the *Naming and downloading* page.
