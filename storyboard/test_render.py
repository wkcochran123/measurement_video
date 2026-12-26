"""Run with python3 -B storyboard/test_render.py. No encoder required."""
import unittest
from unittest.mock import patch

from render import FACT, build, cache_path, select
from poses import poses


class PreviewTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cues = [FACT, *build(write=False)]

    def pick(self, mode, **options):
        selected, _ = select(self.cues, mode, options)
        return [x['title'] for x in selected]

    def test_lookup(self):
        self.assertEqual(self.pick('stanza', NAME='nAtUrAl', CONTEXT='1'),
                         ['Number', 'Natural', 'Rational'])
        self.assertEqual(self.pick('stanza', NAME='002'), ['Natural'])
        self.assertEqual(self.pick('stanza', NAME='000', CONTEXT='1'), ['FACT','Number'])
        self.assertEqual(self.pick('stanza', NAME='The last reading', CONTEXT='1'),
                         ['Two at a time','The last reading'])

    def test_ranges(self):
        self.assertEqual(self.pick('range', FROM='Closure', TO='038'),
                         ['Closure','Keep your eye on the quarter'])
        self.assertEqual(self.pick('episode', EPISODE='01')[0], 'FACT')
        self.assertEqual(len(self.pick('episode', EPISODE='4')), 8)
        self.assertEqual(len(self.pick('storyboard-later')), 69)
        for mode, opts in [('episode',dict(EPISODE='6')), ('range',dict(FROM='9',TO='4')),
                           ('stanza',dict(NAME='unknown')), ('stanza',dict(NAME='2',CONTEXT='-1'))]:
            with self.assertRaises(ValueError):
                self.pick(mode, **opts)

    def test_changed_keys(self):
        def paths(plan):
            return {s['title']:cache_path(b'renderer',s) for s in plan}
        original = paths(self.cues)
        for pose, expected in [('divide', {'Rational'}), ('ticks', {'Rational','Sequence'})]:
            changed = list(poses[pose])
            x,y,r,w = changed[0]
            changed[0] = (x, y+9, r, w)
            with patch.dict(poses, {pose:changed}):
                edited = paths([FACT, *build(write=False)])
            self.assertEqual({t for t in original if original[t]!=edited[t]}, expected)
        self.assertNotEqual(original['FACT'],cache_path(b'new renderer', FACT))


if __name__ == '__main__':
    unittest.main()
