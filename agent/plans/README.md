# Plans

A plan turns one or more problems into an **ordered list of concrete tasks**, each completable
without having to ask the planning stage anything further.

## Lifecycle

1. **Written** when work is agreed and big enough that doing it one step at a time matters.
2. **Consumed one task at a time** while the work runs. Finished tasks are marked in the file so
   the next session starts in the right place.
3. **Closed** via [../skills/close-plan.md](../skills/close-plan.md) once the last task is done and
   landed — which harvests the decisions into permanent documents and then **deletes the plan**.

A plan file that still exists means work that was started and not finished.

## What a plan must contain

- **Closes:** the `TODO-RK-nnn` ids this plan resolves, if any.
- **Documents this work changes:** listed up front, so [close-plan.md](../skills/close-plan.md) has
  something to work from.
- **Tasks**, in order, each with a *done when* that states what counts as finished.
- **Decisions** agreed while the work ran. This is the part most often lost — once the file is
  deleted, anything that never reached a document is gone.

For this project specifically, a *done when* must be explicit about **who verifies it**: the agent
can verify a build or a host-side unit test, but anything about the actual lamp is verified by
Robert on the bench and reported back. A plan that says "done when the ramp looks right" without
saying who looked is not finished being written.

---

*(No plans in progress.)*
