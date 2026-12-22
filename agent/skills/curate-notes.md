# Skill: curate the diary and problem list

A cleanup pass over [../diary.md](../diary.md) and [../../TODO.md](../../TODO.md). Run it **only
when Robert explicitly asks.** It removes entries permanently, so nothing happens without
confirmation.

Neither file is trimmed as it goes: diary entries accumulate until folded into a document, and
problem entries stay until this pass clears them. That is deliberate — it means one review of the
whole picture rather than decisions made one entry at a time.

## Diary pass

1. Read all of `agent/diary.md`.
2. Group entries that say the same thing. Several corrections often point at one missing rule.
3. For each entry or group, propose where it belongs:
   - a behaviour rule for every agent → [../../CLAUDE.md](../../CLAUDE.md)
   - a code convention → [../conventions.md](../conventions.md)
   - a structural rule → the module map in `CLAUDE.md`
   - a domain term → [../glossary.md](../glossary.md)
   - a hardware fact → [../../docs/power-stage.md](../../docs/power-stage.md)
   - nothing to fold, it was a one-off → delete it
4. Show Robert the full list of proposals — what goes where, and what you would delete — and wait
   for confirmation. Apply nothing before that.
5. Apply the confirmed changes.
6. Delete the entries that were folded in or dismissed. Entries marked
   `Incorporated into: not yet` that were not confirmed stay where they are.

## Problem-list pass

1. Read `TODO.md` and look at which entries are marked `**Status:** done`.
2. Check each one against the code before removing it. If unsure, ask rather than assume.
3. Also look for entries still marked open whose problem no longer exists — someone may have fixed
   it without touching the entry. Propose those too, with the evidence.
4. Show Robert the list of entries you would remove and wait for agreement.
5. Remove the confirmed entries. Delete the matching plan file in [../plans/](../plans/) if the
   work it described is finished.
6. **Leave the id counter at the top of the file untouched.** Ids are never reused, so the counter
   only ever goes up, even when entries are removed.

## Rules

- Nothing is deleted without confirmation.
- Never silently reword what someone else wrote. If an entry is unclear, ask what was meant.
- At the end, report what was folded into which document and what was removed, so Robert can see
  it in the diff.
