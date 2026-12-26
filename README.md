# Measurement — The Tragedy of John Henry

The film follows John Henry's telling. Episode 1, Counting, opens with a single fact and the possibility that two bits are masquerading as one. See `measurement/CARD_2/Measurement/Episode01.lean`, lines 93–126.

## Storyboard branch

[Browse the numbered keyframes](keyframes/README.md) · [MacBook setup and cached previews](storyboard/iteration.md)

```sh
make stanzas
make stanza NAME=Natural CONTEXT=1
make episode EPISODE=4
make range FROM=Variation TO=Closure
make storyboard
```

Start with a single stanza. The full storyboard reuses matching clips from earlier previews.

[Browse Episodes 1–5 and 7–13](storyboard/chapters.md) · [Edit and render](storyboard/README.md) · [Session handoffs](agents/README.md)

Run `make storyboard` for the 21:16 chapter animatic or `make storyboard-later` for the 13:48 continuation from Episode 7. Episode 6 is intentionally omitted. The original film and its build targets below remain separate.

## Opening study

Hold black for one second. A single pearl appears. Its surface resolves into six interleaved point sets that turn and separate. Two indistinguishable pearls settle in the frame. Only their positions tell them apart.

This is a visual analogy for Banach–Tarski. The finite samples model the surface only. Each half-sample resolves into a smooth shaded sphere at the end. The animation makes no claim that a finite set doubles in cardinality or that ordinary solid pieces double in volume.

## All four episodes

Run `make complete` for the 16:38 film in `renders/Measurement.mp4`. The three continuous sections join at 13:02 and 15:38 without re-encoding. The file has 13 chapter markers. The last minute brings back Top, Bottom and the Bracket as concentric spherical layers. For a fixed outer radius r and relative thickness h = Δr/r, the volume of the last layer divided by Δr is A(r)(1 − h + h²/3). Its limit is the surface area. The paired arrows show opposing outward normals on the same shared surface. Flux contributions cancel across every internal interface.

## Episodes 1–3 master

Run `make master` on macOS with Python 3 and the Xcode Command Line Tools. It writes `renders/Measurement-shell.mp4` with a front-loaded playback index and five Nero chapter markers for compatible players. The encoded video is copied unchanged from the continuous render.

| Start | Chapter |
| --- | --- |
| 0:00 | Counting |
| 2:20 | Time |
| 4:26 | From nested groups to the torus |
| 6:55 | The Frinkahedron |
| 12:16 | Return to counting |

## Render

On macOS with Xcode Command Line Tools installed, run `make` from this directory. It builds the Objective-C renderer and replaces `renders/film-shell.mp4` with a silent 782-second H.264 preview at 1280 × 720, 30 fps. Generated files stay local.

## Three ways to reach three

After the opening the pair moves apart. The next orb always arrives in the center.

| Seconds | Action |
| --- | --- |
| 12–18.5 | The left orb supplies the new orb. The motion reverses to reset the pair. |
| 18.5–25 | The right orb does the same. |
| 25–31 | Both contribute complementary samples. Hold on three. |

Episode 1 distinguishes iteration from decomposition (402–416) and counting wholes from counting parts (780–785). The three choices of source are a film interpretation. They exhaust the nonempty subsets of two positions when each source can participate once and order is ignored. The Lean code does not define those choices as three successor operations. The resets replay alternatives, outside the serial accumulation described at lines 80–83.

## Breaking the unit, 31–45 seconds

Hold the endpoints fixed. Each refinement halves the unit, from ½ to 1/16. The pearls are boundaries, so 16 parts have 17 boundary points.

## Counting on a line, 45–72 seconds

The two rightmost orbs each supply complementary samples of the next orb. The new center lies one fixed spacing farther right. The active pair advances by one. As the camera pulls back the count speeds up. At small screen spacings the renderer blends the discrete row into a stroke and holds the line. A brief return to the pearls reveals the finite construction behind the apparent continuum.

## From halves to thirds, 72–116 seconds

The divider traces Chebyshev polynomials of degrees 2, 3, 4 and 5 and returns through the same degrees to a flat line. Top and Bottom fade away. At 72 seconds an upper orb supplies a lower one to its right. The last two then supply the next upper orb. Continuing this alternation during the pullback produces two staggered rows. The original divider fades out. The interval between the rows is labeled Bracket as a visual interpretation.

## What if? 116–140 seconds

The rows recede into parallel lines. The camera rolls clockwise through 90 degrees and moves into the bracket. The question appears inside that gap. A fast pullback reveals the same dark interval as a stellar absorption line. The colors and absorption features are illustrative, with no wavelength calibration or particular observed star implied.

## Time, 140–171 seconds

The camera returns to the absorption line, pulls away from the gap and resolves two vertical columns of pearls. The upward pan follows them to a brass pendulum clock. Each half swing takes a second. At the turning point the pendulum releases one pearl into the column below it. The second hand and the pearl releases share a time base.

## Clock and complement, 171–187 seconds

Compare the sides occupied at successive beats. First the clocks agree. Shift the second pendulum by half a cycle and sample again. The periods agree while the sides differ. See Episode 1, lines 1229–1244.

## Distance, 187–193 seconds

A ruler fades in beside the falling orbs. Zero marks the release height. One unit is the center-to-center distance between neighboring orbs in a single settled column.

## Two clocks, 193–206 seconds

Both clocks drop one pearl per second from the same height. The first releases at its turning points. The right clock runs at half speed and swings farther. It releases at each outward and inward crossing of the same angle, half a second before and after each turning point. The pearls fall in aligned rows. Both streams use smaller pearls during the comparison so neighboring pearls remain distinct.

## Horizontal distances, 206–218 seconds

The frame holds on two complete pairs. Both release widths are 180 pixels, or 1.90 ruler units. The horizontal distance between pendulum turning points is 1.90 units for the first clock and approximately 2.60 for the second. The question about the Lorentz transform is a visual analogy.

## The observer, 218–266 seconds

Hide the mechanisms. Each sensor records eight arrivals, then runs another eight-event trial at the same starting phase with a memory of left and right. The first release indices are 40 and 52. The gates sit 1.5 seconds below the release point in the steady part of the fall. The detector readings use the same side functions as the moving pearls.

| Stream | Ordered record | Changes between consecutive events |
| --- | --- | --- |
| Gold | R L R L R L R L | 7 |
| Blue | R R L L R R L L | 3 |

Eight observations give seven intervals. The diagrams join adjacent samples and shade one strip per interval. This is an illustration of accumulating a record, with the side plotted vertically and time horizontally. The interpolation and shaded area are visual choices. See Episode 1, lines 1251–1301 and 1542–1550, and Episode 2, lines 63–74, 834–850 and 1108–1117.

## Groupings of groupings, 266–293 seconds

The sixteen recorded points return to pearls in their original positions. Each stream keeps its event order as the pearls settle into a line. Adjacent arrivals pair up. Translucent shells preserve the pairs as they assemble into fours and eights. A final shell holds both records together as one object.

## One again, 293–315 seconds

The outer sphere becomes opaque and recedes to the size of the original pearl. The opening transformation plays again. Each successive pair supplies a new pearl to its right.

## Moving through the fabric, 315–355 seconds

The ten pearls along X form a row of the same mesh used for the torus. The camera centers on the rightmost pearl, then travels along its column in positive Y. The entire surface of each pearl turns translucent, revealing a gold shell and a blue shell with two pearls each. The camera follows the upper pearl of the blue pair. Each match in size and position advances the lower-left Y counter by one. After five crossings the camera lifts and tilts to show the fabric. Gold marks the initial row and blue marks the forward path.

Run `make track` for a 46-second excerpt in `renders/two-pairs.mp4`. The earlier abstract nested loop is available separately with `make loop`.

## From a plane to a torus, 355–415 seconds

The camera continues around the grid. The surface ripples and the opposite gold edges roll together. After the camera flies through the cylinder, the two blue rims meet. A final orbit shows the hole through the torus.

Run `make surface` to render this minute alone as `renders/surface.mp4`. The 96 × 40 quadrilateral mesh uses one pair of angular coordinates throughout. The first roll preserves the width along the surface. The final bend preserves centerline length and stretches the outside of the bend relative to the inside. The renderer projects each frame from a moving perspective camera and tests visibility against a depth buffer.

## The Frinkahedron, 415–736 seconds

Run `make frinka` for the 321-second chapter at `renders/frinkahedron-shell.mp4`. The camera aims between four pearls on the near wall of the tube. The near wall stays opaque and fills the frame with its blue color, concealing the opposite wall. The illustrated galaxy begins to fade in only once the camera crosses the torus surface.

Run `make boundary` for `renders/boundary.mp4`. The camera begins the pullback at (0, 0, 0.36, 0), inside the filling K = P₆ × P₆ and inside its central w = 0 section. The galaxy remains at the origin. At 7:16 the camera crosses z = √3/2. The first hexagon coordinate is interior, the second is on an edge. This is a point of one prism facet, away from the torus seam. The near hexagonal wall recedes to show the section. The fourth coordinates expand to display the projected Frinkahedron before the hexagons return to squares.

Card 1, §§2.1–2.3 distinguishes the filled product from its boundary. Episode03.lean lines 985–1016 and Episode05.lean lines 203–207 locate the hidden center. Episode08.lean lines 85–90 connect volume, surface and normal motion. Episode12.lean lines 6658–6660 and 6692–6697 distinguish the interior, individual boundary pieces and their intersection. The cut uses the crossing to visualize the interval between now and later in Episode04.lean lines 1203–1208. This timing is a film interpretation.

The solid cube opens into a projection of a tesseract. The first rotation takes place in four dimensions while the camera stays fixed. The camera then orbits the three-dimensional projection. The nested-cube visual follows the sketch in `Measurement/Episode03.lean`, lines 985–1016.

At 8:06 the orange cube tries to swing about a vertical axis through the middle of the rear outer wall. Its front edge meets each side wall and rebounds. The first impact holds for eight seconds as the camera zooms into the contact. Two tangent pearls mark one center-to-center spacing, chosen as one unit of distance. The pivot is an illustrative constraint on this motion. The smaller cube still has room to rotate about its own center.

Card 1 of `measurement/INSTRUCTIONS.pdf`, Definition 2.1 and Proposition 2.2 (PDF pages 41–42), defines the frinkahedron as the boundary of the product of two regular hexagons. To move from the square product to the hexagon product, two additional vertices on each square's boundary move out with the other four to form a regular hexagon. The projected graph now has 36 vertices and 72 edges. Blue and gold distinguish the two edge families. Each family supplies six hexagonal-prism facets.

The highlighted plane is one of the 36 square faces of the shared torus. Its projection looks trapezoidal. It retracts before the camera moves to a corner.

## Midpoints, pearl and tube, 506–576 seconds

Run `make tube` for `renders/corner-shell.mp4`. The 98-second excerpt includes the first P and S waves. The first marked family adds eight blue midpoints to the original sixteen corners. The second adds twelve points, including four where both coordinates are new. These are midpoints in the square factors before perspective projection. The new vertices move outward as the camera pulls back. Only the outer edges bend onto the sphere. The inner surface holds its size until the pearl hides it. The edges between the surfaces stay attached at both ends. Rounding the wireframe is a visual transition to the opening pearl.

Counting resumes with the opening split. The ten pearls become part of a row of thirteen. The rows above and below form a sheet. The two gold boundaries join to make a tube with 24 intervals around the circumference.

## Waves on the tube, 576–648 seconds

Run `make waves` for `renders/waves-tube.mp4`, including six seconds of the roll. The ring follows a single pearl. It moves axially for compression and rarefaction, then tangentially around the rim for shear. The grid lines follow their endpoints. The pulses are prescribed displacements with illustrative speeds and amplitudes. The camera returns to a flat patch for the Fourier analysis.

At 10:04 two opposing P packets overlap, followed at 10:16 by two opposing S packets. At 10:32 a rightward P packet crosses a leftward S packet. The model uses linear superposition. Matching components can reinforce or cancel. Perpendicular components move the pearl in two directions at once. Colors and arrows track the individual packets as they pass through each other.

## Fourier rotation, 648–704 seconds

A new periodic drive replaces the isolated packets. The selected pearl moves horizontally with a four-second period. A transverse component builds at the same frequency with a quarter-cycle phase offset at that site. A discrete Fourier transform of 120 samples of one cycle at each amplitude setting gives the +1 and −1 harmonics of x + iy. The film adds these rotating vectors tip to tail. Equal radii produce a line, unequal radii an ellipse, and a single surviving component a circle. The transform describes the motion. The imposed phase and amplitude relation produces it.

The gold counterclockwise orbit moves left. The same central Fourier construction reverses the sign of the vertical component to produce a blue clockwise orbit, which moves right. Both keep turning as the center returns to the equal-weight double circle. The reference circles show the two pure directions at full radius. The central radii are their weights in the reconstructed motion.

## Orthogonal planes, 704–736 seconds

Run `make circles` for `renders/planes.mp4` including four seconds of the previous shot. The camera rises overhead. The blue plane pivots clockwise about its vertical diameter by 90 degrees. The gold plane remains fixed. The central Fourier construction stays in screen space. The pointer reads the phase of the gold mode times the complex conjugate of the blue mode in their local bases. For phases ±φ this is 2φ. A normalized pair of these amplitudes can represent a spinor under a rotation about one axis. Orthogonality of the displayed planes alone does not imply that transformation law.

## Return to counting, 736–782 seconds

Run `make field` to see the last 50 seconds in `renders/linked.mp4`. The central diagram dissolves as the two perpendicular orbits move to a common center. A single arc follows the gold and blue pearls, then its previous positions trace out the shell. This is an illustrative field, with no specific force law assumed. The camera pulls back until the outer lines resolve into a single orange pearl. The opening split and the two-parent counting rule resume, ending on ten pearls.

## Episode 4 study — Doing the rite

Run `make rite` for `renders/rite-both.mp4`. This standalone 84-second study picks up the ten pearls at the end of Episode 3. It follows Episode04.lean lines 351–355, 878–906, 932–959 and 1076–1078. The equal-speed comparison and the choice of a Euclidean plane are film interpretations.

A and C are two units apart. Raising the middle pearl by one unit gives a right triangle with legs √2 and √2. Two travelers start together at A. One goes directly to C and one visits B. Moving B anywhere along the segment preserves equality. Moving B off the segment increases the length. For a perpendicular displacement h at the midpoint, the excess is 2(√(1 + h²) − 1). The last four excursions halve h each time. The excess approaches zero quadratically.

### The same three pearls on a sphere

Run `make sphere-rite` for `renders/sphere-rite.mp4` with two seconds of the planar ending. Blue measures straight chords in three dimensions. Gold measures shortest great-circle arcs along the unit sphere. The dashed lines join A directly to C. The solid paths visit B. Both inequalities use distances between pearl centers in the same units. The 120° separation of A and C gives a direct chord of √3 and a shortest arc of 2π/3. At the midpoint of the arc the two chords through B total 2, while the two arcs total 2π/3. Episode04.lean lines 1191–1195 discuss breaking a geodesic at an intermediate point.

### Parallel transport and Foucault’s pendulum

Run `make foucault` for a 74-second clip with two seconds of lead-in, or `make episode4` for the full 2:36 study in `renders/episode4.mp4`. The first three episodes remain a separate film.

B moves to the north pole. The two equatorial corners are right angles and the angle at B is 120°. The arrow is parallel transported around A → B → C → A by rotating it about the normal to each great-circle leg. The dial compares its initial and final directions in the same tangent plane at A. The 120° clockwise change equals the spherical excess in magnitude.

The dial then becomes a view of the local floor. Each trial compresses one sidereal day into ten seconds. The small-angle Foucault model gives a clockwise precession of 360° × sin(latitude) relative to that floor in one day. The north pole, 30° N and the equator give 360°, 180° and 0°. The gold dot tracks one end of the swing line. The bob oscillates on a separate illustrative timescale. The moves between latitudes reset the experiment and are excluded from the day count.

## Rendering on another Mac

Install the Xcode Command Line Tools with `xcode-select --install` if needed. Check that `python3 --version` works. From the project directory, run `time make complete` to build the whole movie. Generated movies stay in the ignored `renders/` directory. Copy `renders/Measurement.mp4` separately if you want to watch it offline without rendering.

For a quick timing check, run `make renders/opening` once, then `time make foucault`. This renders a 74-second excerpt. Multiply its elapsed time by about 13.5 for a rough full-film estimate. Scene complexity varies, so time a full build when you need an accurate number.
