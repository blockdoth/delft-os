# First stage boot

_Joeri, 2024-02-27_

The boot stage is working in non-virtualized memory whereas the main kernel code should be in a virtual address space. The first stage code should be located within the `.boot` sector (see `info ld`, read it carefully) and the rest of the code should be in `.text`.

We had problems with accidentally making cross calls so we decided to split the code base into different folders, hence the split folder structure.
