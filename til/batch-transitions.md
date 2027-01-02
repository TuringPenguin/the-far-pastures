# Catch a batch update that changes the wrong records

Two records start with a counter of 2. Only the first qualifies for an increment. Checking the sum would accept both (3, 2) and (2, 3). Write down the expected state of each record before inspecting the update loop.

| After step | First crop | Second crop |
|---|---:|---:|
| Water only the first, advance | 3 | 2 |
| Water neither, advance | 3 | 2 |
| Water only the second, advance | 3 | 3 |

The middle step catches a flag that remains set. The full fixture checks seven slots, including empty soil, a saturated counter and a growing crop in the last slot. It also checks that soil dries and that terrain and species survive every step.

**Reuse.** For a nightly quota job, give two accounts equal starting balances and different eligibility. Check balances by account ID after each run, including a run with no eligible accounts. Compute expectations by hand for the tiny fixture. Reusing the production eligibility function could hide the same mistake in both places.

**Limit.** This checks the update given the supplied inputs. It cannot tell whether the scheduler invokes it twice.

**Proof.** [advance_field_day](../src/world/terrain.c) and [expected state table](../tests/field_day.c), revision `e308d66`. Agent ran this on 2026-12-30. Success is silent with exit status 0.

```sh
out=$(mktemp -d) &&
cc -std=c17 -Isrc tests/field_day.c src/world/terrain.c -o "$out/day" &&
"$out/day"
```
