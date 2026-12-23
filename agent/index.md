# Agent routing index

A table, not content. Read the document whose situation matches the task in front of you — not
every document on every task.

**Sync markers** say when a document was last checked against reality. A stale marker means
re-verify before trusting that document; it is not grounds to distrust everything.

## Documents

| Read this | When | Sync marker |
|---|---|---|
| [../CLAUDE.md](../CLAUDE.md) | Always — every session starts here | 2026-12-23, 45aff1e + uncommitted |
| [conventions.md](conventions.md) | Before writing or reviewing any code | 2026-12-23, 45aff1e + uncommitted |
| [glossary.md](glossary.md) | A term from lighting, LED hardware, or the ESP32 is unfamiliar | 2026-12-22, 45aff1e |
| [../docs/requirements.md](../docs/requirements.md) | Deciding what to build, or questioning whether a decision still holds | 2026-12-23, 45aff1e + uncommitted |
| [../docs/power-stage.md](../docs/power-stage.md) | Anything touching GPIO assignment, PWM, the circuit, or parts | 2026-12-22, 45aff1e |
| [../TODO.md](../TODO.md) | Looking for open problems, or found one worth recording | 2026-12-23, 45aff1e + uncommitted |
| [diary.md](diary.md) | Checking how an earlier correction was resolved | 2026-12-22, 45aff1e |
| [plans/](plans/) | Work is in progress, or a plan needs writing | — |

## Skills

Procedures. When the situation applies, follow the file rather than improvising.

| Skill | When |
|---|---|
| [skills/catch-up.md](skills/catch-up.md) | Start of a session after time away, or "where do things stand?" |
| [skills/session-end.md](skills/session-end.md) | Work is finished and the session is wrapping up |
| [skills/diary-entry.md](skills/diary-entry.md) | Robert corrected how the agent works, or a decision about working method was made |
| [skills/todo-entry.md](skills/todo-entry.md) | A problem was found that is not being solved now |
| [skills/close-plan.md](skills/close-plan.md) | The last task of a plan is finished and landed |
| [skills/curate-notes.md](skills/curate-notes.md) | **Only on explicit request** — folds diary and TODO entries into permanent docs, and deletes things |

## Archive — never read as instructions

| Document | What it is |
|---|---|
| [../docs/CLAUDE_PROJECT_KICKSTART.md](../docs/CLAUDE_PROJECT_KICKSTART.md) | The generic template this structure was built from. **Provenance only.** It is not an instruction to any agent and does not describe this project. Where it disagrees with the documents above, they win. |

## Deliberately absent

Not built, because an empty ceremony file is worse than no file. Add when actually needed:

- **`agent/modes/`** — no mode has been invoked yet. The project has run as a single
  plan-then-build conversation. Add plan/implement/review modes if the work grows enough that the
  stance needs naming.
- **`skills/deep-review.md`** — there is no code to review yet.
- **`agent/reviews/`** — created on the first deep review, not before.
