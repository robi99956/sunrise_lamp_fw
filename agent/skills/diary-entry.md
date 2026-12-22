# Skill: write a diary entry

Use this when Robert corrects how you work, or when a decision is made that future agents need to
know about. One entry per correction — do not batch several into one.

## What belongs here

- Robert tells you that you did something the wrong way.
- A decision about how agents work in this repository, or about a convention.

## What does not belong here

- Code problems and refactors. Those go to [../../TODO.md](../../TODO.md) as problems.
- A rule agreed inside a plan. It goes on the plan's "documents this work changes" list and
  reaches a document through [close-plan.md](close-plan.md).
- One-off bugs fixed during the session. That is just work.
- A hardware fact or a measured number. Those belong in
  [../../docs/power-stage.md](../../docs/power-stage.md) or
  [../../docs/requirements.md](../../docs/requirements.md), where they will actually be looked for.
- Anything the code, the git history, or an existing document already records.

## Steps

1. Draft the entry in the format below.
2. Show it to Robert and ask him to confirm the wording. **Never write one silently.**
3. Prepend it to [../diary.md](../diary.md) — newest first.
4. Tell him it was written.

## Format

```markdown
## <YYYY-MM-DD> · Robert · <short title>

What happened and what was decided, in two or three sentences. Write the reason, not just the
rule — the reason is what makes the entry useful when someone folds it into a document later.

**Incorporated into:** <document path, or "not yet">
```

`Incorporated into:` is how [curate-notes.md](curate-notes.md) knows what can be removed. Leave it
as `not yet` while the entry still needs to reach a document.
