# Film inventory

These are **seconds in the 998-second study**, measured from black. The 1,276-second animatic has its own [time sheet](../../storyboard/chapters.md). The middle column suggests places to reuse footage. It is an editorial crosswalk and does not assign final chapter lengths.

| Film seconds | Material and candidate stanza | Files and quick build |
| --- | --- | --- |
| 0–31 | First split and three alternatives for the third pearl · Number, Natural | opening.m |
| 31–72 | Divide the unit, count right and bend the line · Rational, Sequence, Polynomial | study.h, curves.h |
| 72–140 | Upper and lower rows, bracket, absorption line · Sample, Trial | curves.h, spectrum.h |
| 140–218 | Clock, complement, scale and second clock · PigeonHole | clock.h, comparison.h |
| 218–266 | Two records, phase and accumulated strips · Study, Area | study.h, comparison.h |
| 266–315 | Pairing and nested groups, count resumes · Abstraction, Sum | groups.h |
| 315–355 | Choose a child and step through the mesh · Product, Basis | passage.h, make track |
| 355–415 | Reveal, ripple, roll and close · Basis | surface.h, make surface |
| 415–506 | Galaxy, boundary, tesseract, solid-wall contact · Basis and Measurement | frinka.h, enclosure.h, make boundary |
| 506–576 | Midpoint families, curved exterior and tube · Polynomial, Spline | rounding.h, tube.h, make tube |
| 576–648 | P and S pulses and superposition | waves.h, make waves |
| 648–736 | Opposite harmonics and perpendicular orbits | rotation.h, planes.h, make circles |
| 736–782 | Connecting arc, orange pearl and ten-count handoff | field.h, make field |
| 782–828 | Triangle detour and half-height trials · Cult through Gospel | rite.h, make rite |
| 828–866 | Chords and arcs · Truth | sphereRite.h, make sphere-rite |
| 866–938 | Parallel transport and pendulum · Variation, SpaceTimePath | foucault.h, make foucault |
| 938–998 | Thickness, accumulation, limiting layer and flux · SpaceTimePath to YarnTheory | shells.h, make renders/gauss.mp4 |

## Code landmarks

The executable is one translation unit. opening.m includes the scene headers and dispatches frames. The include order makes shared helpers available. study.h supplies text and overlay helpers. surface.h supplies vectors, projection, depth and pearl shading. storyboard/animatic.h uses the same pearl and text primitives. Avoid compiling headers as separate translation units without first separating shared declarations.

The original default target builds the long first section. Several excerpt targets include lead-in frames. Consult the offsets in opening.m before converting timecodes. The legacy spinor.h file is not the active field-line ending.

## History anchors

| Commit | Use |
| --- | --- |
| 5cf9b0a | Fixed inner surface during rounding |
| ef828ac | Original planar triangle |
| 7471f5b | Spherical inequality |
| 18198d0 | Pendulum |
| 9c0ea8d | Joined film with shells |
| 9ee9185 | The beginning, branch point |
| 2a23895 | First Episodes 1–5 storyboard |
