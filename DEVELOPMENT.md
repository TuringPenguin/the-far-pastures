# Developing The Far Pastures

Start with [what a player should be able to do](ROADMAP.md). Check the [current evidence and work queue](PROGRESS.md) before picking an assignment. The [agent instructions](AGENTS.md) govern execution. The [curriculum](FarPastures-Curriculum.md) is a library of problems we can draw from.

## What we're trying to become good at

Aaron's priorities are systems engineering (30), software architecture (30), leading AI-assisted engineering (30), independent game development (4) and computer science (6). These weights guide choices between learning opportunities. Aaron manages his own time. A satisfying game remains the acceptance test for product decisions.

For example, a simulation slowdown could exercise all three primary skills. Aaron predicts which data the processor touches, decides what observable behavior must survive a layout change and specifies a comparison that could reject a faster implementation. An agent can build the benchmark and alternatives. Aaron interprets the results and can keep the original.

Aim for comprehensive architectural understanding even when most implementation goes unread. Aaron should be able to trace authority over state, explain dependencies, predict failures and find where to intervene. We chose an illustrative starting point of writing about 10% and reading about 30% of the code. Don't count lines or impose quotas. Try lighter review on low-risk work when evidence supports it.

## Choose the work

| Session | Aaron | Agent | Useful stopping point |
|---|---|---|---|
| Production | Define the experience and play the result | Implement, integrate, test and report | A player can demonstrate one new behavior |
| Deep engineering | Predict, derive, implement or diagnose one mechanism | Teach, challenge and build experimental support | An independent result with a known limitation |
| Architecture and supervision | Propose a design, choose constraints and supply a failure case | Critique alternatives, then execute an agreed assignment | A decision or an implementation Aaron can accept or reject |

Choose whichever session fits. Either stream can advance alone. During a production session, keep optional questions for later. During study, a disposable program is sufficient. Avoid adding an engine feature just to practice it.

## Decide how much to learn

| Level | Independent capability |
|---|---|
| L0 · Operate | Use the result and recognize an obvious failure |
| L1 · Specify | State the contract, dependencies, ownership and failure behavior |
| L2 · Reason | Explain the mechanism and predict a changed case |
| L3 · Diagnose | Locate an unfamiliar defect and modify the system |
| L4 · Construct | Design and build a representative mechanism with ordinary references |

Target L3 on consequential systems. Select L4 problems from the [competency map](FarPastures-Curriculum.md#competency-map). Deep systems work can follow a measurement through memory layout, caches, virtual memory, compiler output and instruction execution. Go down to hardware construction when curiosity or a real question warrants it.

An implementation can come first. Inspect it, predict a change and test the most important gap. When Aaron reserves a problem, leave that part to him. A successful transfer to an unfamiliar case is evidence to stop repeating familiar work. Skipping an exercise creates no obligation.

## Decide how much to review

Choose Aaron's review depth for each change independently of his learning goal. Assess how precisely behavior is specified, how visible a failure would be, what it can affect, the cost of reversal and the harm of a missed defect. Raise scrutiny where failures are silent, widespread or costly. The agent still inspects and verifies its entire change.

| Depth | Aaron checks | Example |
|---|---|---|
| R0 · Outcome | Inspect the result as useful. Source reading is optional. | Representative converted sprites |
| R1 · Contract | Check interfaces, ownership, dependencies and externally visible errors | SDL audio adapter |
| R2 · Mechanism | Trace selected paths, review the algorithm and challenge evidence | Movement across a field boundary |
| R3 · Detailed | Inspect critical paths, invariants and recovery against independent cases | A save migration that might discard an unlock |

A familiar array growth routine can merit R3 when failure could lose the world. An exploratory cache benchmark can be an L4 exercise without requiring a detailed review of the harness. Split a mixed change when the important path would be hard to see.

## Hand off work while away

1. Agree on a player outcome or technical result, scope, exclusions, an independent expected result, evidence and a stop condition. Record only what the next person needs. Aaron can authorize a specific ready item in one sentence.
2. On assignment, the agent checks current files, protects unrelated work and carries the task through verification. If a reserved decision arises, isolate it and finish independent authorized work. Keep a failing example if a test or assumption breaks.
3. On return, Aaron sees a demonstration or reproducer, the relevant diff, checks run, gaps and provisional decisions. At R2 or R3 offer the evidence before explaining the implementation. Aaron can accept, reject or narrow the work. Move the assignment through the [work queue](PROGRESS.md#work-queue) as evidence arrives. Record significant results in the checkpoint before retiring accepted work.

Start with one assignment. A ready item does not launch work. With explicit parallel authorization, try independent assignments before splitting a shared feature. Agree on interfaces, file ownership, a common fixture and one integrator. Expand only when combined checks catch integration mistakes and review stays manageable.

## Keep a reusable example

Borrow two habits from Simon Willison's [Hoard things you know how to do](https://simonwillison.net/guides/agentic-engineering-patterns/hoard-things-you-know-how-to-do/) and [What is agentic engineering?](https://simonwillison.net/guides/agentic-engineering-patterns/what-is-agentic-engineering/). Keep working examples you can combine later. Have the agent execute the adaptation against expectations you choose.

- **Find.** Search the [TIL index](til/README.md) by problem before starting unfamiliar work. Compare the old assumptions to the new context. Try combining examples when the pieces fit.
- **Extract.** When a surprising failure, useful experiment or successful delegation yields something worth finding again, the agent drafts or updates a short Markdown note and links it in the index. Skip routine recaps. No daily quota or writing assignment.
- **Prove.** Include a concrete case, the mechanism, a limit and a use outside the game. Link the smallest working source and test, record the revision when available, and give a replay command with expected and observed results. Label unrun ideas explicitly. If a useful example has no durable home, consider a small standalone demonstration.
- **Transfer.** Aaron can add a prediction or explain a new use when it serves his study goal. Only record independent competence in the checkpoint when demonstrated. When reuse exposes a missing assumption, correct the original note.

## Adjust the experiment

At a milestone, record a short observation about playable progress and rework, independent systems reasoning, a design decision that held up or changed, and a delegated result Aaron could evaluate. Existing evidence counts. No timesheets.

About monthly, when working together, offer one small unaided check on a consequential subsystem. Ordinary documentation is fine. Predict a failure, diagnose a changed fixture or implement a small extension. Record assistance honestly. Aaron can skip it.

- If navigation or diagnosis gets harder, trace one path together and reserve the next representative failure.
- If review consumes the savings, split the risky part out and automate a check on the rest.
- If generated work needs repeated correction, narrow the assignment and improve the expected result before increasing concurrency.
- If lessons crowd out play, defer optional study and delegate a complete playable slice.
- If a polished feature changes no interesting player decision, revisit the design before expanding it.
