# Skill: write a problem-list entry

Use this when a problem has to be recorded in [../../TODO.md](../../TODO.md). Any agent that finds
a problem it is not solving uses this skill rather than leaving the problem unrecorded.

`TODO.md` holds **problems, not solutions.** The solution is the planning stage's job later, in
[../plans/](../plans/).

## What belongs here

- A problem that needs a decision before anyone can fix it.
- A problem touching more than one file, or a refactor.
- Debt found while doing something else and deliberately not fixed now.
- **A hardware risk that is accepted for now** — but check first whether it belongs in the "known
  deviations" table of [../../docs/power-stage.md](../../docs/power-stage.md) instead. A deviation
  is a deliberate, settled choice; a problem is something still wrong.

## What does not belong here

- Anything fixable at that exact line with no decision needed. That is an inline `// TODO`.
- A correction to how agents work. That is [diary-entry.md](diary-entry.md).
- An approach, a task breakdown, or a verification plan. Those belong in a plan.
- An open question that is simply waiting on Robert — those live in the open-questions table in
  [../../docs/requirements.md](../../docs/requirements.md).
- Something an existing entry already covers. Extend that entry instead.

## Steps

1. Read `TODO.md` first and check that no entry already covers it.
2. Draft the entry in the format below. State what is wrong and what it costs, **not how to fix
   it**.
3. Show it to Robert and ask him to confirm the wording. **Never write one silently.**
4. Take the next free id from the counter comment at the top of the file and raise the counter.
   Ids are never reused, even after entries are removed.
5. Append the entry, keeping the file in ascending id order.
6. Tell him it was written.

## Format

```markdown
## TODO-RK-<number> — <short problem statement>

**Status:** open

What is wrong, in a short paragraph, with a few sentences of context where the problem is not
obvious. Say what happens as a result — in behaviour, in what the lamp does, or to whoever debugs
it next. Refer to related entries by id.
```

When the work is finished the entry is marked `**Status:** done`, with one sentence saying what
was done and when. A fact or decision worth keeping goes into a document, never into the status
line — the line is deleted with the entry. It stays until a curation pass removes it; see
[curate-notes.md](curate-notes.md).
