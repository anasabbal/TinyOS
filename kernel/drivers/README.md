# drivers

Describe the purpose and planned contents of `kernel/drivers/` here.
## Detailed implementation plan

Drivers own hardware protocol and expose narrow subsystem interfaces. They depend on architecture primitives and should not be included by higher layers directly; register with console, timer, input or block subsystems. Bound all hardware waits, keep IRQ handlers short, and expose absent-device errors cleanly.
