# Skill: end of session

Follow this when the work is finished and the session is wrapping up.

If [close-plan.md](close-plan.md) ran this session and the work ended there, its approval already
covered the documents: do step 1, then go straight to step 4.

## 1. Summarise

Tell Robert what was done, what was not, and anything left half-finished. Be honest about failing
checks and skipped steps. **Distinguish what was verified from what was only built** — a clean
compile says nothing about the lamp.

## 2. Work out what needs updating

Go through this list and propose what you intend to change:

- Which documents did this work invalidate? A changed convention affects
  [../conventions.md](../conventions.md) or [../../CLAUDE.md](../../CLAUDE.md); a changed term
  affects [../glossary.md](../glossary.md); a deviation fixed or added affects the "known
  deviations" lists in [../conventions.md](../conventions.md) (code) or
  [../../docs/power-stage.md](../../docs/power-stage.md) (hardware).
- Did a module appear, move, or get renamed, or did a responsibility move between two? That is the
  module map in `CLAUDE.md`. A new file inside an existing module following the naming convention
  needs no edit.
- **Did any hard physical constraint change** — GPIO assignment, PWM frequency or resolution, the
  duty floor, part selection, current budget? That is the constraints table in `CLAUDE.md` *and*
  `docs/power-stage.md`, and it probably invalidates reasoning elsewhere. Say what else it affects.
- **Did a bench measurement replace a calculated number?** Update the figure and remove it from
  the "all figures calculated" deviation. This is the most valuable documentation change this
  project can receive.
- Did a requirement or decision change? That is
  [../../docs/requirements.md](../../docs/requirements.md), including its open-questions table.
- Are there pending diary entries — corrections never written down? See
  [diary-entry.md](diary-entry.md).
- Are there problem-list candidates found during the work but never proposed?
- If you worked from a plan, which tasks are finished? Record it in the plan. If the plan is
  complete, follow [close-plan.md](close-plan.md) instead of deleting it.

## 3. Ask permission, then update

Ask Robert explicitly before editing any documentation, and wait. When he agrees:

- Update the documents you listed.
- Move the sync marker of each document you changed, in [../index.md](../index.md) and in the
  document's own header, to the current commit — or, with no commits, to the working tree and
  today's date. Do not invent a position.

## 4. Write `handoff.md`

`handoff.md` is Robert's own file at the repo root, gitignored, per-developer. Never commit it.

If it already exists with his own structure, follow his structure. Otherwise use
[../templates/handoff.md](../templates/handoff.md).

Always record enough position to catch up with his own tools later — branch, commit, uncommitted
state — **plus the physical state**: parts ordered or arrived, what is built, what was measured.
Git cannot recover any of that.

## 5. Report

Say which files changed and which sync markers moved. **Do not commit anything** — writing to the
repository is Robert's alone.
