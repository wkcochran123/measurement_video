# Shared notebook

This directory travels with the video source. Each task gets a small Markdown note. Durable decisions go into the topic pages below. Keep one writer per task note. A note on a different branch becomes visible here only after the change is shared.

## Start a session

```sh
git status --short --branch
git worktree list
git log -3 --oneline
python3 agents/status.py .
```

Read the note covering your task or the affected scene. Check for overlap in the files and render paths. To start independent work, copy [the task template](templates/task.md) to `agents/tasks/<topic>-<short-id>.md`. Use a topic people can find from another checkout. To resume a handoff, record the new session and starting revision in that note.

## Where things are

| Question | Page |
| --- | --- |
| What is the current cut and what was checked? | [Continuation](tasks/storyboard-e07-e13.md), [Storyboard handoff](tasks/storyboard-e01-e05.md) and [three-pass pilot](tasks/three-pass-pilot.md) |
| How do the episodes map to code? | [Source map](notes/source-map.md) and [chapter sheet](../storyboard/chapters.md) |
| Which creative decisions should survive a rewrite? | [Direction](notes/direction.md) |
| Which existing shots can I use? | [Film inventory](notes/film.md) |
| Which ideas are analogies? | [Math and physics](notes/math.md) |
| Where is the next useful work? | [Review queue](notes/queue.md) |
| How do I avoid colliding with other sessions? | [Parallel work](processes/parallel.md) |
| How do I regenerate one piece? | [MacBook workflow](../storyboard/iteration.md) and [cache handoff](tasks/stanza-cache.md) |
| How do I build, inspect or move the project? | [Render and travel](processes/render.md) |
| How do we split a shot between sessions? | [Keyframe process](processes/transitions.md) and [assignment](templates/transition.md) |
| What goes in a review? | [Review template](templates/review.md) |

## End a session

Leave the branch and relevant commit IDs, checks actually run, unresolved questions and one concrete next step. Use `active`, `blocked`, `handoff` or `done` as the status. Record dependencies by repository and revision. Distinguish user direction from proposals. Keep secrets, machine-specific account details, chat transcripts and generated media out of this notebook.

The summary command reads only the roots you pass it. For example, `python3 agents/status.py . ../measurement` checks two local checkouts. More paths can be supplied for other projects or worktrees. It does not fetch, switch branches, edit notes or launch agents.
