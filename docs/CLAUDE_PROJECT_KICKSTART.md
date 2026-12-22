> # ⚠ ARCHIVE — do not follow this document
>
> This is the **generic template** that `CLAUDE.md` and `agent/` were originally built from, on
> 2026-12-22. It is kept for provenance only: to show where the structure came from and to answer
> "why is it like this?".
>
> **It is not an instruction to any agent, and it is not a description of this project.** Where it
> disagrees with the live documents, the live documents win — they were adapted for a hardware
> project with physical state that this template does not account for.
>
> Read [../agent/index.md](../agent/index.md) instead. Nothing here should be applied directly.

# Claude project kickstart

How to set up a `CLAUDE.md` + `agent/` operating system for a new repository, extracted from
a working instance (a Go CLI project). Two parts:

- **Part 1 — Always true.** Structure and discipline that doesn't depend on language, domain, or
  team size. Copy this as-is.
- **Part 2 — Ask before you build.** A question bank, grouped by topic. Answers to these are what
  turn the generic skeleton into a real `CLAUDE.md`, `agent/conventions.md`, `agent/glossary.md`,
  and the rest.

Use it like this: read Part 1 once, ask the Part 2 questions (only the groups that are relevant),
then write the actual files using the answers. Don't ask everything up front if the project is
small — ask what you need for the first real task and fill in the rest later.

---

## Part 1 — Always true

### 1. Two audiences, two directories

- `docs/` — human-facing. `README.md` is the human entry point.
- `agent/` — written for the agent: routing, conventions, vocabulary, decisions, modes, skills,
  plans, reviews.
- A subject that serves both is written **once**, in `docs/`, and linked from `agent/index.md`.
  Never fork the same explanation into two places — it will drift.
- `CLAUDE.md` at the repo root is the one file every session starts from. It stays short: what the
  repo is, where to find more, the working rules that apply regardless of mode.

### 2. Routing, not reading everything

- `agent/index.md` is a table, not content: "read this document when `<situation>`". The agent
  reads only what the index points it to for the current task, not every document on every task.
- Any document whose content is a claim about the *current* state of the code (a package map, a
  glossary entry, a design doc) carries a **sync marker** — the commit or date it was last checked
  against. A stale marker is a visible signal to re-verify before trusting the document, not grounds
  to silently distrust everything.

### 3. Never guess

- If the system's behavior, a protocol, an external contract, or developer intent is unclear, ask
  — don't infer from the code and proceed. A wrong guess compounds; a short question doesn't.
- Documentation records meaning, relationships, invariants, and *why* — it points at code, it never
  restates what code already says legibly.

### 4. Modes are optional, explicit, and bounded

- A **mode** is a named stance the agent takes for the whole session when the developer invokes it
  (common split: one mode that designs/plans without touching code, one that implements already-agreed
  work, one that reviews critically and proposes problems rather than fixes). If no mode is named,
  say so once and fall back to the baseline working rules in `CLAUDE.md`.
- Every mode file states its **authority boundary** explicitly — what it decides on its own versus
  what it must bring back to the developer as a question. An implementer that quietly makes an
  architectural call is the single most common failure mode to guard against here.

### 5. Three kinds of record, three different lifetimes

| Record | Holds | Lifetime | Written via |
|---|---|---|---|
| **Diary** (`agent/diary.md`) | Corrections the developer gave, and decisions about *how the agent works* — not code fixes. Newest first, one entry per correction, with the *reason*, not just the rule. | Accumulates until folded into a permanent doc. | A skill, only after the developer confirms the wording. Never written silently. |
| **Problems list** (`TODO.md`) | Problems, **not solutions** — what's wrong and what it costs. Stable IDs, never reused even after an entry is removed. | Stays until resolved or withdrawn. | A skill, confirmed by the developer before the entry is written. |
| **Plans** (`agent/plans/`) | One or more problems turned into an ordered list of concrete tasks, each one completable without asking the planning stage anything further. | Exists only while the work is in progress — deleted when closed. | Written by the planning mode; consumed one task at a time by the implementing mode. |

A diary entry that gets folded into `CLAUDE.md`/`conventions.md`/the glossary is marked
`Incorporated into: <doc>` so a later cleanup pass knows it can be deleted. An entry not yet folded
in says `not yet` and stays.

### 6. Skills are procedures, not suggestions

- A **skill** is a step-by-step file for a recurring situation: starting a session after time away,
  ending one, recording a decision, recording a problem, closing a finished plan, running a deep
  review, periodically cleaning up the diary/TODO backlog. When its situation applies, follow the
  file — don't improvise a shortcut.
- At minimum, have skills for: **session start** (catch-up), **session end** (summarize, propose doc
  updates, get permission, write a handoff), **record a decision**, **record a problem**, **close a
  plan**, and **periodic curation** (fold accumulated diary/problem entries into permanent docs, run
  only on explicit request — it deletes things).

### 7. Session continuity without shared state

- A **handoff** file (gitignored, per-developer, never assumed to exist for someone else) is the
  bridge between sessions: where the developer left off, what's finished vs. half-finished, next
  steps, open questions, and enough position info (branch, commit, uncommitted state) that the
  developer can verify it with their own tools.
- Catch-up at session start reads the handoff, then checks what actually changed since (don't trust
  commit messages alone — read the diffs that matter), then open work, then whether any doc's sync
  marker looks stale. The output is a short briefing, not a transcript of everything read.
- Session end asks permission before touching any documentation, updates only what the session's
  work actually invalidated, moves sync markers, then writes the handoff.

### 8. Working discipline

- Batch questions by kind with a **fixed labeling scheme** the developer can answer by label alone
  (e.g. questions get letters, options within a question get roman numerals, everything else gets
  numbers) — consistency here is what makes terse replies possible.
- Big picture in the chat message; depth lives in the plan or design doc. One topic per message.
- Edit with proper diff-producing tools, not scripted rewrites of whole files — every change should
  be something the developer can review as a diff.
- Version control (or any system of record) is **read-only for the agent** by default: read whatever
  commands reveal state, never commit/push/stash/reset/deploy. The developer does all of that. State
  this explicitly rather than assuming it's obvious.
- Flag irreversible or externally-visible actions explicitly and get a go-ahead before taking them —
  this generalizes past version control to anything with a real side effect (a live system, a real
  device, an external call, spending money, sending something). Say plainly which operations are the
  safe/offline/dry-run equivalent and which are live.
- Agree with the developer before running anything expensive or repeatable (builds, full test
  suites, long scans); don't re-run on your own initiative "just to check."
- Update documentation only at the end of a task, with explicit permission — not as you go.
- Prefer the smallest mechanism that solves the task. No abstraction with one implementation, no
  field or layer nothing uses yet, nothing built "for later." Delete dead code; don't comment it out.
- A comment earns its place only by saying what the code cannot — an external constraint, a
  non-obvious decision, a workaround for something upstream. If a reader could derive it from the
  file in front of them, the comment should be the thing that's deleted, not the thing that stays.

### 9. Review discipline

- Fix severity to a small number of tiers with firm definitions (a common split: **blocking** —
  must fix before the work is considered done; **should-fix** — real, but safe to leave with a
  stated reason; **debt** — bigger than this change, becomes a problem-list entry) so the tiers mean
  the same thing across different kinds of review.
- Challenge every finding before it's reported: is this actually reachable, does something already
  prevent it, is the behavior deliberate? What survives is confirmed; what doesn't is recorded as
  refuted (with the reason) so the next review doesn't re-raise it.
- Keep a visible **known-deviations** list for things the codebase currently violates on purpose or
  by inherited debt, so a reviewer doesn't re-report them as new findings every time.
- State plainly what was actually measured/run versus skipped, and why — never report a number that
  wasn't actually produced.

---

## Part 2 — Ask before you build

Work through the groups that apply; skip ones that clearly don't matter for the project at hand.
Each question says what it feeds, so you can tell which answers are load-bearing.

### A. Language & tooling
*(feeds `agent/conventions.md`, the verification block in `CLAUDE.md`)*

1. Primary language(s) and framework(s)?
2. Naming conventions — casing per identifier kind (packages/files/types/functions/locals), any
   house rules that diverge from the language's own norm (e.g. an interface prefix), and constructor
   naming patterns?
3. Error-handling idiom — exceptions, error values, Result/Either types? The wrapping/propagation
   convention, and the rule for when something is allowed to exit the process directly versus must
   be returned up the call stack?
4. The exact verification command block — build, lint/vet, format-check, test, and any
   variant/flag/platform builds that must each be checked separately?
5. Test conventions — framework, co-location vs. separate test tree, naming pattern, whether tests
   run in parallel, what must never touch (real network, real hardware, production data), how
   "golden"/expected values are pinned (inline vs. fixture files) and against what source of truth?
6. Is there already a style guide or lint config to link rather than re-describe?

### B. Repository shape
*(feeds the package/module map in `CLAUDE.md`, `agent/index.md`)*

7. Single repo, monorepo, or a submodule/subtree whose parent may not be checked out (i.e., does
   version control even work reliably from here)?
8. What are the top-level packages/modules/services, and what does each own? Is there a dependency
   direction that must hold (what may depend on what, and what must never import what)?
9. Any generated files that must never be hand-edited? Where are they generated from, and what
   regenerates them?
10. Any build variants, feature flags, or platform-specific builds that each need their own
    verification pass, and does a "green" result on one ever mean less than it looks like (e.g.
    passing vacuously because the gated code isn't present on this branch)?

### C. Safety & blast radius
*(feeds the working rules in `CLAUDE.md` — this is the one group to never skip)*

11. What actions in this project touch something real/external/irreversible — a production system,
    a physical device, a live API, real money, a real message sent to a real person? These need an
    explicit go-ahead every time, not just a one-time approval.
12. Is there a safe/offline/dry-run/sandboxed equivalent for those actions? If so, that's the
    default; the live version is the exception that needs asking.
13. Where do secrets/keys live, how are they kept out of version control, and what's the override
    mechanism for local testing (env var, flag, local file)?

### D. Output / interface contract
*(feeds `CLAUDE.md`'s working rules, `agent/conventions.md`)*

14. Does anything else — another program, a script, a CI job — parse this project's output? If so,
    what exactly is the contract (format, stream, schema) and what's free-form diagnostic noise that
    must never leak into the same place?
15. Is there a wire format, external API contract, or schema this project must stay faithful to, and
    what would make a change to it expensive or backward-incompatible for someone outside this repo?

### E. Domain vocabulary
*(feeds `agent/glossary.md`)*

16. Is there domain-specific vocabulary (protocol terms, business terms, acronyms, internal jargon)
    dense enough that an agent would otherwise have to guess meaning from context? If yes, that's
    worth a glossary; if the domain is thin, skip this file entirely rather than padding it.
17. Are any of those terms owned by an external system (a spec, a partner's API, firmware) rather
    than by this codebase? Mark those as such — they should never be "fixed" locally.

### F. Modes
*(feeds `agent/modes/*.md`)*

18. Which stances does this project actually need? The common three (plan/design without touching
    code, implement already-agreed work, review critically without fixing) cover most projects, but
    a data-heavy project might want an "analysis" mode, a migration-heavy one a "migration" mode,
    etc. Don't create a mode nobody will invoke.
19. For each mode: what can it decide alone, and what must it escalate to the developer?

### G. Review checklist
*(feeds `agent/skills/deep-review.md` and its sub-checklists)*

20. What categories matter here beyond the generic (correctness, tests, dependencies, docs drift)? —
    security, performance, data integrity, accessibility, cost, whatever is domain-specific.
21. What's actually measurable by a tool for each category (coverage, static analysis, a vulnerability
    scanner, a race detector, a linter), and what can only be judged by reading code?

### H. People & process
*(feeds the handoff template, session-end skill)*

22. Solo developer or a team? If a team, does `handoff.md` (or equivalent) need to account for more
    than one developer's copy existing, or is "never assume another developer's copy exists" still
    the right default?
23. Is there an existing issue tracker / ticket system this project's problem-list should defer to,
    or does it need its own lightweight one as described in Part 1 §5?

---

## Minimal file skeleton

```
CLAUDE.md                 # entry point: what this is, package/module map, working rules
README.md                 # human entry point
docs/                     # human-facing documentation
TODO.md                   # problems, with stable ids
handoff.md                # gitignored, per-developer, session continuity
agent/
  index.md                # routing table + sync markers
  conventions.md           # language/tooling rules, with a "known deviations" section
  glossary.md              # domain vocabulary, only if the domain warrants it
  diary.md                 # corrections & decisions, newest first
  modes/
    <mode-a>.md
    <mode-b>.md
  skills/
    catch-up.md
    session-end.md
    diary-entry.md
    todo-entry.md
    close-plan.md
    curate-notes.md
    deep-review.md         # only if the project is big enough to need one
  plans/
    README.md               # explains the plan lifecycle; empty otherwise
  templates/
    handoff.md
  reviews/                  # created on first deep review, not up front
```

Start minimal: a thin `CLAUDE.md`, an `agent/index.md` with mostly empty rows, and the skills that
cover session start/end plus recording a decision. Add `glossary.md`, modes, and the deep-review
skill only once the project is big enough that they'd actually get used — an empty ceremony file is
worse than no file.

---

## Appendix A — Copy-paste skill templates

These six are process, not code — they came out close to verbatim-reusable across languages and
domains. Paste each into the path in its heading and adjust only the bracketed/project-specific
bits (which document holds the package map, whether version control is reliable here, etc.).

### `agent/skills/catch-up.md`

```markdown
# Skill: catch up

Use this at the start of a session when the developer has been away, or when they ask where things
stand. The output is a short briefing that gets them working again without reading anything
themselves.

Read, in this order:

## 1. `handoff.md`

Their own notes: current focus, status, next steps, open questions, and the position they left
behind. If the file does not exist, say so — it means either a first session or an earlier session
that ended without one.

## 2. What happened since

Use whatever version control (or equivalent system of record) this project has to see what changed
since the position recorded in the handoff — commits, deployments, merged branches. If this project
notes that version control does not run reliably from here (see `CLAUDE.md`), say so plainly and
work from the handoff and the working tree instead of guessing.

Show, in order: what landed upstream since the recorded position, any uncommitted/local changes
still in the tree, and recent history on the current branch.

**Do not stop at commit messages or changelog entries.** They are often short, or say less than
they should. Read the actual changes when they're small enough to; above a size threshold, read a
summary of what changed first, then the diffs that touch what the developer was working on or that
affect any output/interface contract (see `CLAUDE.md`) — those change what every caller or consumer
sees.

Then describe what *changed*, not what the message claimed.

## 3. Generated or externally-sourced files

If this project has files that are generated or pulled from an external source (see
`agent/conventions.md`), check they are present and not stale, and whether anything in the handoff
says what they were generated from. A missing or stale one may mean the project will not build or
run correctly.

## 4. Open work

The problem list (`TODO.md`) and `agent/plans/` for plans in progress. A plan file that still
exists means work that was started and not finished — check how far its tasks got.

## 5. Documentation drift

Compare each document's sync marker (see `agent/index.md`) against the current state. If the thing
it describes moved and the marker did not, the document may be stale — say so, so nobody trusts a
document that no longer matches.

## The briefing

Keep it short enough to read in a minute:

1. **Where you left off** — their focus and the state it was in.
2. **What changed since** — what matters to them, and why. Skip anything irrelevant rather than
   listing everything.
3. **State of the tree** — uncommitted changes, anything missing or stale, anything that will not
   build or run.
4. **Next step** — the first thing from their own next-steps list, or from the plan in progress.
5. **Waiting on you** — open questions from the handoff, problem-list entries needing confirmation,
   stale documentation.

If something in the handoff no longer matches reality — work already done by someone else, a branch
that was merged — say so plainly. That is the most valuable thing this briefing does.
```

### `agent/skills/session-end.md`

```markdown
# Skill: end of session

Follow this when the work is finished and the session is wrapping up.

If [close-plan.md](close-plan.md) ran this session and the work ended there, its approval already
covered the documents: do step 1, then go straight to step 4.

## 1. Summarise

Tell the developer what was done, what was not, and anything left in a half-finished state. Be
honest about failing checks and skipped steps.

## 2. Work out what needs updating

Go through this list and propose what you intend to change:

- Which documents did this work invalidate? A changed convention affects `agent/conventions.md` or
  `CLAUDE.md`; a changed term or concept affects `agent/glossary.md`; a deviation fixed or added
  affects the "known deviations" list in `agent/conventions.md`.
- Did a package/module/service appear, move, get renamed, or did a responsibility move between two?
  That is the package/module map in `CLAUDE.md`. A new file inside an existing unit that follows the
  naming convention is already covered and needs no edit.
- Did anything about the project's output or interface contract change — a flag, an endpoint, a
  format? That is `CLAUDE.md`, `agent/glossary.md` and `README.md`.
- Are there pending diary entries — corrections the developer made that were never written down?
  See [diary-entry.md](diary-entry.md).
- Are there problem-list candidates found during the work but never proposed?
- If you worked from a plan in `agent/plans/`, which tasks are finished? Record that in the plan so
  the next session starts in the right place. If the plan is complete, follow
  [close-plan.md](close-plan.md) instead of deleting it.

## 3. Ask permission, then update

Ask the developer explicitly before editing any documentation, and wait for the answer. When they
agree:

- Update the documents you listed.
- Update the sync marker (see `agent/index.md`) of each document you changed, to the current
  position in version control — or, when that is not available here, the working tree's date,
  rather than inventing one.

## 4. Write `handoff.md`

`handoff.md` is the developer's own file, gitignored (or otherwise excluded from version control),
and it is per-developer — never assume another developer's copy exists, and never commit it.

If the file already exists and the developer has given it their own structure, follow their
structure. Otherwise use [../templates/handoff.md](../templates/handoff.md).

Always fill in enough position information (branch, commit/revision, anything equivalent) that the
developer can catch up with their own tools after time away. When version control does not run
reliably here, say so in that section and record what the working tree held instead.

## 5. Report

Say which files changed and which sync markers moved. Do not commit anything — writing to the
repository is the developer's alone, unless this project has explicitly agreed otherwise.
```

### `agent/skills/diary-entry.md`

```markdown
# Skill: write a diary entry

Use this when the developer corrects how you work, or when a decision is made that future agents
need to know about. One entry per correction — do not batch several into one.

## What belongs here

- The developer tells you that you did something the wrong way.
- A decision about how agents work in this repository, or about a convention.

## What does not belong here

- Code problems and refactors. Those go to `TODO.md` as problems.
- A rule agreed inside a plan. It goes on the plan's "documents this work changes" list and reaches
  a document through [close-plan.md](close-plan.md).
- One-off bugs fixed during the session. Those are just work.
- Anything the code, the project's history, or an existing document already records.

## Steps

1. Draft the entry in the format below.
2. Show it to the developer and ask them to confirm the wording. Never write one silently.
3. Prepend it to `agent/diary.md` — newest first.
4. Tell the developer it was written.

## Format

```markdown
## <YYYY-MM-DD> · <developer name> · <short title>

What happened and what was decided, in two or three sentences. Write the reason, not just the
rule — the reason is what makes the entry useful when someone folds it into a document later.

**Incorporated into:** <document path, or "not yet">
```

`Incorporated into:` is how [curate-notes.md](curate-notes.md) knows what can be removed. Leave it
as `not yet` when the entry still needs to reach a document.
```

### `agent/skills/todo-entry.md`

```markdown
# Skill: write a problem-list entry

Use this when a problem has to be recorded in [../../TODO.md](../../TODO.md). The reviewing mode
proposes most of them, but any agent that finds a problem it is not solving uses this skill rather
than leaving the problem unrecorded.

`TODO.md` holds **problems, not solutions**. The solution is the planning mode's job later, in
[../plans/](../plans/).

## What belongs here

- A problem that needs a decision before anyone can fix it.
- A problem that touches more than one file, or is a refactor.
- Debt found while doing something else and deliberately not fixed now.

## What does not belong here

- Anything fixable at that exact line, needing no decision. That is an inline `// TODO` or
  whatever this language's equivalent is.
- A correction to how agents work, or a decision about a convention. That is
  [diary-entry.md](diary-entry.md).
- An approach, a task breakdown or a verification plan. Those belong in a plan.
- Something an existing entry already covers. Extend that entry instead of adding a second one.

## Steps

1. Read `TODO.md` first and check that no entry already covers the problem.
2. Draft the entry in the format below. State what is wrong and what it costs, not how to fix it.
3. Show it to the developer and ask them to confirm the wording. Never write one silently.
4. Take the next free id from the counter comment at the top of the file and raise the counter. Ids
   are never reused, even after entries are removed.
5. Append the entry, keeping the file in ascending id order.
6. Tell the developer it was written.

## Format

```markdown
## TODO-<INITIALS>-<number> — <short problem statement>

**Status:** open

What is wrong, in a short paragraph, with a few sentences of context where the problem is not
obvious. Say what happens as a result — in behaviour, in what a caller or consumer sees, or to
whoever debugs it next. Refer to related entries by id.
```

When the work is finished the entry is marked `**Status:** done`, with one sentence saying what was
done and when. A fact or decision worth keeping goes into a document, never into the status line —
the line is deleted with the entry. It stays there until a curation pass removes it — see
[curate-notes.md](curate-notes.md).
```

### `agent/skills/close-plan.md`

```markdown
# Skill: close a plan

Use this when the last task of a plan in `agent/plans/` is finished and its code is committed (or
otherwise landed, if this project doesn't commit per task). It replaces deleting the plan file by
hand. A plan holds decisions the developer agreed while the work ran; once the file is gone,
anything that did not reach a document is lost.

The work should be committed/landed before you start, so the sync markers can point at a real
position.

## 1. Check that it is really done

Every task is finished, and every check that needed the developer's own environment (something that
couldn't run inside this session) has a recorded result. List anything still open. The developer
decides whether it blocks closing or moves to `handoff.md`.

## 2. Documents

Go through the plan's "documents this work changes" and draft each edit. Then read the plan's
decisions and any "also fixes" list again and look for anything that is not on that list — this
second pass is what catches a rule agreed in conversation that no diff shows. Each rule goes where it
will be looked for: a convention to `agent/conventions.md`, a structural one to the package/module
map in `CLAUDE.md`, a term to `agent/glossary.md`, a user-facing change to `README.md`.

A deviation this plan fixed comes off the "known deviations" list in `agent/conventions.md`; one it
knowingly left behind goes onto it.

## 3. Impact beyond this codebase

If this project has an output/interface contract, a wire format, or touches external/live systems
(see `CLAUDE.md`), state back to the developer what now behaves differently for a caller or consumer
— or say plainly that there is none. It is not written to a file; it is what they need before they
trust the change in production or against real external systems.

## 4. Problem-list entries

Each id in the header's "closes" list gets `**Status:** done` with one sentence saying what was done
and when. Anything worth keeping went into a document in step 2, not into the status line.

## 5. Diary

Entries written while the plan ran get their `Incorporated into:` updated where step 2 folded them
in. See [diary-entry.md](diary-entry.md).

## 6. One approval

Show the developer everything from steps 2–5 as one list and wait. When they agree, apply it, move
the sync marker of each document you updated to the current position — or, when that's not available
here, to the working tree and date — and delete the plan file.

## 7. Hand over

Continue with [session-end.md](session-end.md).
```

### `agent/skills/curate-notes.md`

```markdown
# Skill: curate the diary and problem list

A cleanup pass over `agent/diary.md` and `TODO.md`. Run it **only when the developer explicitly
asks**. It removes entries permanently, so nothing happens without confirmation.

Neither file is trimmed as it goes: diary entries accumulate until they are folded into a document,
and problem-list entries stay until this pass clears them. That is deliberate — it means one review
of the whole picture rather than decisions made one entry at a time.

## Diary pass

1. Read all of `agent/diary.md`.
2. Group entries that say the same thing. Several corrections often point at one missing rule.
3. For each entry or group, propose where it belongs:
   - a behaviour rule for every agent → `CLAUDE.md`
   - a convention → `agent/conventions.md`
   - a structural rule → the package/module map in `CLAUDE.md`
   - a domain term → `agent/glossary.md`
   - nothing to fold, it was a one-off → delete it
4. Show the developer the full list of proposals — what goes where, and what you would delete —
   and wait for confirmation. Do not apply anything before that.
5. Apply the confirmed changes to the documents.
6. Delete the entries that were folded in or dismissed. Entries marked `Incorporated into: not yet`
   that were not confirmed stay where they are.

## Problem-list pass

1. Read `TODO.md` and look at which entries are marked `**Status:** done`.
2. Check each one. An entry is marked done when the work was finished, but verify it against the
   code before removing it — and if you are unsure, ask rather than assume.
3. Also look for entries still marked open whose problem no longer exists. Someone may have fixed
   it without touching the entry. Propose those for removal too, with the evidence.
4. Show the developer the list of entries you would remove and wait for agreement.
5. Remove the confirmed entries. Delete the matching plan file in `agent/plans/` if the work it
   described is finished.
6. **Leave the id counter at the top of the file untouched.** Ids are never reused, so the counter
   only ever goes up, even when entries are removed.

## Rules

- Nothing is deleted without confirmation.
- Never silently reword what someone else wrote. If an entry is unclear, ask what was meant.
- At the end, report what was folded into which document and what was removed, so the developer
  can see it in the diff.
```

---

## Appendix B — Mode skeleton

Modes are the domain-flavored part of this system — copy a finished mode file across projects and
you'll paste in authority boundaries and rules that don't actually apply here. Use this
fill-in-the-blanks skeleton instead: it forces you to answer the questions in Part 2 §F for *this*
project rather than inheriting someone else's answers. Delete any section that genuinely doesn't
apply; don't leave a placeholder unresolved.

### `agent/modes/<mode-name>.md`

```markdown
# <Mode name> mode

<!-- One short paragraph: what stance this mode takes, and what it explicitly does NOT do.
     e.g. "You produce designs and implementation plans, not code" or
     "You implement work that has already been agreed; you are not here to redesign it." -->

<One-paragraph framing of the stance.>

## The limit of your authority

<!-- The most important section. List the specific decision categories this mode must escalate to
     the developer rather than resolve alone: moving a responsibility between packages/modules,
     changing an external/output contract, introducing a new abstraction or dependency, picking
     among several valid approaches with real trade-offs. Be concrete to this project. -->

**You do not <decide X> on your own.** <List the specific decision categories for this project.>
Bring the question to the developer; do not resolve it and mention it afterwards.

If the agreed approach turns out not to work, stop and say so with the reason. Do not substitute
your own judgment silently.

## Before <doing the work this mode does>

<!-- What must be read/understood before this mode starts producing anything. Usually: the
     package/module map, the conventions doc, and the code/area the task touches. -->

1. Read `agent/conventions.md` and `CLAUDE.md`'s package/module map first — what each part owns,
   and the rules the result has to follow, are constraints on the output, not suggestions.
2. <Any other mode-specific reading: a design doc, the glossary, prior plans, the relevant code.>
3. Ask the developer about anything you do not know. <A design/change/review built on a guess is
   worse than no output at all.>

## What this mode produces

<!-- The concrete shape of this mode's output. Fill in only what applies:
     - a planning mode: the required sections of a design or plan, how tasks are structured, what
       "done when" must specify
     - an implementing mode: the standard code is written to, what counts as finished
     - a reviewing mode: the checklist categories and the severity scheme -->

<Define the output shape here.>

## Rules

<!-- Mode-specific constraints beyond the project-wide working rules in CLAUDE.md. Common ones:
     "prefer the smallest mechanism that solves the problem", "respect package/module boundaries",
     "never touch a live/external system unless the developer asks", "one task at a time, in
     order, stop between tasks for review". -->

- <Rule 1>
- <Rule 2>

## Finishing

<!-- What this mode does when its piece of work is done. -->

1. <Agree with the developer which verification applies, then run it.>
2. Report what actually happened; never describe work as done when something failed or was
   skipped.
3. <Hand-off step — e.g. "if this was the plan's last task, follow close-plan.md, then
   session-end.md".>
```
