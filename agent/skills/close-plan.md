# Skill: close a plan

Use this when the last task of a plan in [../plans/](../plans/) is finished and its code is
committed. It replaces deleting the plan file by hand. A plan holds decisions agreed while the
work ran; once the file is gone, anything that did not reach a document is lost.

The work should be committed before you start, so sync markers can point at a real position.

## 1. Check that it is really done

Every task finished, and every check needing Robert's own environment — **every bench measurement
included** — has a recorded result. List anything still open. Robert decides whether it blocks
closing or moves to `handoff.md`.

A plan whose tasks are coded but never run on hardware is **not** finished. Say so rather than
closing it.

## 2. Documents

Go through the plan's "documents this work changes" list and draft each edit. Then read the plan's
decisions again and look for anything *not* on that list — this second pass is what catches a rule
agreed in conversation that no diff shows.

Each rule goes where it will be looked for:
- a code convention → [../conventions.md](../conventions.md)
- a structural rule → the module map in [../../CLAUDE.md](../../CLAUDE.md)
- a term → [../glossary.md](../glossary.md)
- a hardware fact, measurement, or part change → [../../docs/power-stage.md](../../docs/power-stage.md)
- a requirement or a resolved open question → [../../docs/requirements.md](../../docs/requirements.md)
- a physical constraint → the constraints table in `CLAUDE.md` **and** `docs/power-stage.md`

A deviation this plan fixed comes off the relevant "known deviations" list; one it knowingly left
behind goes onto it.

## 3. Impact on the built object

State back to Robert what now behaves differently **on the actual lamp** — or say plainly that
nothing does. Be explicit about anything affecting:

- behaviour during boot, reset, or brownout (the outputs-off-by-default guarantee),
- the duty floor or anything else about the bottom of the ramp,
- GPIO assignment or PWM parameters, if a board already exists,
- whether a part already bought is still the right part.

This is not written to a file. It is what he needs before he trusts the change on hardware
hanging over his bed.

## 4. Problem-list entries

Each id in the plan's "closes" list gets `**Status:** done` with one sentence saying what was done
and when. Anything worth keeping went into a document in step 2, not into the status line.

## 5. Diary

Entries written while the plan ran get their `Incorporated into:` updated where step 2 folded them
in. See [diary-entry.md](diary-entry.md).

## 6. One approval

Show Robert everything from steps 2–5 as one list and wait. When he agrees, apply it, move the
sync marker of each updated document to the current commit — or, with no commits, the working tree
and today's date — and delete the plan file.

## 7. Hand over

Continue with [session-end.md](session-end.md).
