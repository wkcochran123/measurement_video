"""Read-only summary of explicit local repositories and their task notes."""
import re
import subprocess
import sys
from pathlib import Path


def git(root, *args):
    result = subprocess.run(['git', '--no-optional-locks', '-C', str(root), *args],
                            capture_output=True, text=True)
    return result.stdout.strip() if result.returncode == 0 else ''


def report(path):
    root = Path(path).expanduser().resolve()
    if git(root, 'rev-parse', '--show-toplevel') != str(root):
        print(f'{root}  (not a Git root)')
        return
    head = git(root, 'rev-parse', '--short', 'HEAD') or 'unborn'
    state = git(root, 'status', '--short', '--branch').splitlines()
    print(f'{root}  {head}  {state[0] if state else "status unavailable"}')
    for line in state[1:]:
        print('   ', line)
    notes = sorted((root/'agents/tasks').glob('*.md'))
    for note in notes:
        fields = dict(re.findall(r'^- (Status|Scope|Next|Owner|Branch) *[—-] *(.+)$',
                                 note.read_text(encoding='utf-8'), re.M))
        print(f'  [{fields.get("Status","note")}] {note.stem}')
        for key in ('Branch','Owner','Scope','Next'):
            if key in fields:
                print(f'    {key} — {fields[key]}')
    if not notes:
        print('  No agents/tasks notes here.')


if __name__ == '__main__':
    for arg in sys.argv[1:] or [Path(__file__).resolve().parents[1]]:
        report(arg)
