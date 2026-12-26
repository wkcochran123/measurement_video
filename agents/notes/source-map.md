# Text, references and chapter boundaries

Source repository [wkcochran123/measurement](https://github.com/wkcochran123/measurement/tree/c607f3801883140a799d6379a8a97cf2db91355e/CARD_2/Measurement) was read at `c607f3801883140a799d6379a8a97cf2db91355e` on `v0.999a-rc1`. The usual sibling path is `../measurement/CARD_2/Measurement`. The video repository can render independently. The checked-in [declaration index](../../storyboard/declarations.json) contains identifiers and line numbers. The [chapter sheet](../../storyboard/chapters.md) links each declaration to the pinned text.

| Episode | Chapters | Key source points |
| --- | ---: | --- |
| 1 | 7 | FACT line 98. Number 154, CarrierProcess 253, DISTINGUISHABLE 298. The comment there describes the recurring order. Natural 355, CountingProcess 418, ADMISSIBLE 490. Sample 1108, Trial 1451. |
| 2 | 7 | Study 71 begins the records. Area 847 introduces time increments. PigeonHole 1011, GaugeProcess 1086 and MEASURABLE 1134 connect counts and events. |
| 3 | 9 | DigitalProcess 306 explains a silent slot. Sum 621 and Product 753 lead to Basis 940. The hidden center occurs around 985–1016. Spline 1312 carries forward. |
| 4 | 8 | ArmWaveProcess 54 and BULLSHIT 102 complete Spline. Cult 300 introduces the triangle. Variation 888, BigRedDogProcess 1002 and LOCAL 1054. See 1026–1028 for the calculus analogy. SpaceTimePath 1123 and CalculusProcess 1223 continue into Episode 5. |
| 5 | 6 | UNIVERSAL 53 closes the prior chapter. YarnTheory 82, LOGICAL 367. ComputerProgram.lean line 7 supplies the inductive used around Episode05 line 394. ElaborationProcess 490 leads to HALTED 544. Closure 1032 resolves to INFERRED 1207. |

There are 37 inductives, 37 structures, 37 closing classes and the opening FACT. Preserve identifiers exactly. The episode numbers count new inductives. The three closing results at the end of Episode 5 are the hypothetical result, the actual result and the viewer's conclusion.

## Updating the reference

1. Identify the chosen revision of the text. Inspect relevant diffs including ComputerProgram.lean and comments near changed declarations.
2. Run `make storyboard-check`. This compares names, kinds, order, file names and lines. It cannot detect prose-only edits at the same positions.
3. When deliberately advancing the reference, review the scanner in storyboard/build.py. It recognizes top-level declarations at column zero and inserts ComputerProgram before ElaborationProcess. Revisit that rule if the text changes.
4. Refresh using `python3 -B storyboard/build.py ../measurement/CARD_2/Measurement --refresh`. Update the pinned source revision in build.py and these notes. Align shots and poses, regenerate and inspect the sheet. Include the index and sheet in the same change.

The separate geometric reference is Card 1 of measurement/INSTRUCTIONS.pdf, especially definition 2.1 and proposition 2.2 on PDF pages 41–42. Consult it for the filled hexagon product, its boundary and their shared torus.

## Episodes 7–13

Episode 6 is intentionally absent. Keep Closure’s open ring at the start of Episode 7. See [episode timings and editing](../../storyboard/README.md) and the [continuation handoff](../tasks/storyboard-e07-e13.md).

The earlier triples give way to other forms. The chapter boundaries in the later modules are editorial. Each stanza gives a hold, mechanism and result, identified by three increasing line numbers. The generator checks these against nonblank lines in the pinned source files and compares whole-file SHA-256 fingerprints in storyboard/later/source.json. When changing revisions, inspect each changed passage and rerun the checks before replacing the fingerprints. The generator uses Python and the checked-in cues without invoking Lean.

| Episode | Material to preserve |
| --- | --- |
| 7 | Follow the named questions upward through the instances, then back from the yarn model to a click. |
| 8 | Track the length of each tape. The last reciprocal crosses the threshold by a tiny amount. The inset magnifies it. |
| 9 | The 31 assembly steps become nine groups. Retain their order from the first ledger mark through the lit display. |
| 10 | The reviewer traverses 36 addresses in reverse. Keep the page rail stable. |
| 11 | Replay the same mark forward. Page one contributes zero lifts. The verdict carries 35. |
| 12 | The ant uses the torus update at lines 5923–5927. Show sampled states as time accelerates. Its blank grid, position and direction return at step 4592. |
| 13 | The two counts lead to the bent card. Follow the tape through several readings. The ending compresses the selected reading back to the original pearl as a visual bookend. |
