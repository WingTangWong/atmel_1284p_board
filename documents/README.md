# Forge 1284 reference documents

**Navigation:** [Project home](../README.md) · [Hardware design](../hardware/Forge1284/README.md) · [Examples](../examples/README.md) · [Libraries](../libraries/README.md) · [Discussion report](../Forge1284-Discussion-Report.md)

This folder contains convenient review copies and source records for Forge 1284 Rev A. The authoritative editable schematic, PCB, manufacturing data and assembly exports are in [`hardware/Forge1284/`](../hardware/Forge1284/README.md).

## Board documentation

| File | Use |
|---|---|
| [Forge1284-Schematic.pdf](Forge1284-Schematic.pdf) | Full schematic PDF for quick viewing or printing |
| [Forge1284-RevA.png](Forge1284-RevA.png) | Rendered board view |
| [Forge1284-BOM.csv](Forge1284-BOM.csv) | Human-readable component and stock summary |
| [found_atmel_atmega_1284p.png](found_atmel_atmega_1284p.png) | Original photo used to identify the MCU from the parts bin |

## Detailed project records

- [KiCad project and hardware instructions](../hardware/Forge1284/README.md)
- [MightyCore Standard pin map](../hardware/Forge1284/Assembly/MightyCore-Standard.csv)
- [Assembly BOM](../hardware/Forge1284/Assembly/BOM.csv), [SMT BOM](../hardware/Forge1284/Assembly/SMT-BOM.csv), and [placement file](../hardware/Forge1284/Assembly/SMT-CPL.csv)
- [Electrical and connectivity audit](../hardware/Forge1284/Checks/Connectivity-and-timing.txt), [ERC report](../hardware/Forge1284/Checks/ERC.rpt), and [DRC report](../hardware/Forge1284/Checks/DRC.txt)
- [Chronological discussion and engineering record](../Forge1284-Discussion-Report.md)

## Revision and status

These files describe Rev A. The board has not been assembled or bench-validated. Check the hardware README’s [first-article procedure](../hardware/Forge1284/README.md#first-article-checks) before treating reset timing, USB behavior, fit or upload reliability as demonstrated.
