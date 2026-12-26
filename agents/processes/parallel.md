# Working across sessions

## Ownership

The local checkout named `video` corresponds to `wkcochran123/measurement_video`. The sibling checkout `measurement` supplies the text. Other repositories are independent until a task identifies a dependency. Keep the work and commits in the repository the user named. Record a cross-repo dependency in each participating task note when working in both.

Use one branch and worktree per independent writer when working concurrently. For example, from this repository a session assigned the opening might use the following commands with an unused path and branch.

```sh
git worktree add -b shots/number ../video-number storyboard
cd ../video-number
cp agents/templates/task.md agents/tasks/number-opening.md
```

Each worktree has its own ignored renders directory. Avoid two renderers writing to the same output. Even different targets may recompile the same executable. For parallel edits to the same scene, agree which session owns the integration pass.

## Hot spots

| Shared path | Coordination point |
| --- | --- |
| opening.m and Makefile | Dispatch, start times, output flags and dependencies |
| master.py and join.m | Chapter offsets, duration checks, media file names |
| storyboard/shots.txt and poses.py | Divide by stanza and named poses |
| storyboard/chapters.md | Regenerate from the merged cues, then review the diff |
| storyboard/declarations.json | Refresh only against a deliberate source revision |
| README.md and agents/notes | Keep topic edits small and link from task notes |

## Exchange

A local note is advisory. Separate worktrees do not automatically share edits. Use `git show branch:agents/tasks/name.md` for a committed note on another local branch and `python3 agents/status.py . ../video-number` to inspect both worktrees. On separate machines, share the commit and branch through the agreed remote. Read the relevant changes before integrating.

Check `git diff --stat` and stage named files. Inspect `git diff --cached` for another session's staged work before committing. Preserve unrelated edits. Record which tests ran on the integrated revision. Only publish to the destination the user requested.
