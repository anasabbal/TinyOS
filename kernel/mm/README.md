# mm

Describe the purpose and planned contents of `kernel/mm/` here.
## Detailed implementation plan

Own physical frames, virtual mappings and kernel dynamic allocation. Keep physical and virtual address types distinct; define ownership when mapping/unmapping; preserve kernel mappings across address spaces; and enforce W^X and user/kernel separation.
