# Things we know how to do

Search by the problem you're solving. Each TIL (Today I Learned) points to running code, a way to check it and a limit on what it proves. Dates record verification. The [checkpoint](../PROGRESS.md) tracks what Aaron has independently demonstrated.

| Question | Useful for |
|---|---|
| [How do I reject a click one pixel outside a scrolled grid?](grid-picking.md) | C integer division, spreadsheets, hit testing, half-open bounds |
| [How do I catch a batch update that quietly changes the wrong records?](batch-transitions.md) | State machines, daily jobs, independent expected results, testing delegated work |

## Reuse in another project

Give the agent access to this directory and the source checkout. Run commands from the root of The Far Pastures. If a link drifts, use the recorded Git revision to recover the example. The notes also contain concrete cases you can take elsewhere without the code.

For example, here's a handoff for a spreadsheet editor.

> Read til/grid-picking.md and til/batch-transitions.md in The Far Pastures. Use the first example to map a click to a cell and the second to test a fill operation. Adapt to the editor's coordinate system. On a 5 × 3 sheet with 48 × 16 pixel cells and no scroll, a click at (239, 47) should change only the bottom-right cell. At (240, 47) nothing should change. Verify every cell and report any assumptions that differed from the examples.

That combination is a proposed application. Only the individual examples have been run here.
