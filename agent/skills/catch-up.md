# Skill: catch up

Use this at the start of a session after time away, or when Robert asks where things stand. The
output is a short briefing that gets him working again without reading anything himself.

Read, in this order:

## 1. `handoff.md`

His own notes: current focus, status, next steps, open questions, and the position he left behind.
If the file does not exist, say so — it means either a first session or a session that ended
without one.

## 2. What happened since

Use git to see what changed since the position recorded in the handoff. Git is **read-only** here
— read status, log and diffs freely; never commit, push, stash or reset.

Show, in order: what landed since the recorded position, anything uncommitted still in the tree,
and recent history on the current branch.

**Do not stop at commit messages.** Read the actual diffs when they are small enough; above that,
read a summary first, then the diffs touching what Robert was working on. For this project, pay
particular attention to any change to **GPIO assignment, PWM parameters, or the duty floor** —
those are constraints the rest of the design is built on, and a change to one invalidates
reasoning elsewhere.

Then describe what *changed*, not what the message claimed.

## 3. The physical side

This project has state that git cannot see. Check the handoff for:

- **Parts** — ordered, arrived, or not yet bought. Work can be blocked by delivery.
- **Hardware** — nothing built, breadboarded, etched, or mounted; and what was last measured.
- **Bench results** — any number that came from the real lamp rather than from calculation.
  Everything in `docs/power-stage.md` is calculated until Robert says otherwise.

A design document that is still entirely predictions is not wrong, but say so rather than letting
it read as measured fact.

## 4. Open work

[../../TODO.md](../../TODO.md) and [../plans/](../plans/). A plan file that still exists means work
started and not finished — check how far its tasks got. Also check the open questions in
[../../docs/requirements.md](../../docs/requirements.md); some block nothing, and some block
purchases.

## 5. Documentation drift

Compare each sync marker in [../index.md](../index.md) against current state. If the thing a
document describes moved and its marker did not, say so, so nobody trusts a stale document.

## The briefing

Short enough to read in a minute:

1. **Where you left off** — his focus and its state.
2. **What changed since** — what matters, and why. Skip the irrelevant rather than listing it.
3. **State of the tree** — uncommitted changes, anything stale or missing.
4. **State of the hardware** — parts, build, and what has actually been measured.
5. **Next step** — the first item from his next-steps list, or from the plan in progress.
6. **Waiting on you** — open questions, unconfirmed TODO entries, stale documentation.

If something in the handoff no longer matches reality, say so plainly. That is the most valuable
thing this briefing does.
