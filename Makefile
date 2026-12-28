preview: renders/opening
	./renders/opening

RENDER_SOURCES = opening.m curves.h spectrum.h clock.h comparison.h study.h groups.h surface.h passage.h frinka.h waves.h rotation.h planes.h field.h rounding.h tube.h enclosure.h rite.h sphereRite.h foucault.h shells.h storyboard/animatic.h

renders/opening: $(RENDER_SOURCES)
	mkdir -p renders
	clang -O3 -fobjc-arc -framework CoreText -framework CoreGraphics -framework Foundation -framework AVFoundation -framework CoreVideo -framework CoreMedia opening.m -o $@

loop: renders/opening
	./renders/opening --loop

surface: renders/opening
	./renders/opening --surface

track: renders/opening
	./renders/opening --track

master: renders/Measurement-shell.mp4

renders/film-shell.mp4: renders/opening
	./renders/opening

renders/Measurement-shell.mp4: renders/film-shell.mp4 master.py
	python3 master.py

frinka: renders/opening
	./renders/opening --frinka

waves: renders/opening
	./renders/opening --waves

circles: renders/opening
	./renders/opening --circles

field: renders/opening
	./renders/opening --field

tube: renders/opening
	./renders/opening --tube

boundary: renders/opening
	./renders/opening --boundary

rite: renders/opening
	./renders/opening --rite

sphere-rite: renders/opening
	./renders/opening --sphere-rite

.PHONY: foucault episode4
foucault: renders/opening
	./renders/opening --foucault

episode4: renders/opening
	./renders/opening --episode4

renders/join: join.m
	mkdir -p renders
	clang -O2 -fobjc-arc -framework Foundation -framework AVFoundation -framework CoreMedia join.m -o $@

renders/gauss.mp4: renders/opening
	./renders/opening --gauss

renders/episode4.mp4: renders/opening
	./renders/opening --episode4

.PHONY: complete
complete: renders/film-shell.mp4 renders/episode4.mp4 renders/gauss.mp4 renders/join
	./renders/join
	python3 master.py --complete

.PHONY: storyboard storyboard-later storyboard-check stanza stanzas episode range
export NAME EPISODE FROM TO CONTEXT FORCE

stanzas:
	python3 -B storyboard/render.py stanzas

storyboard storyboard-later stanza episode range: renders/opening renders/join
	python3 -B storyboard/render.py $@

LEAN_DIR ?= ../measurement/CARD_2/Measurement
storyboard-check:
	python3 -B storyboard/build.py "$(LEAN_DIR)"

.PHONY: storyboard-review
renders/check-board: storyboard/check.m
	mkdir -p renders
	clang -O2 -fobjc-arc -framework AVFoundation -framework CoreMedia -framework AppKit storyboard/check.m -o $@

storyboard-review: renders/check-board
	python3 storyboard/verify.py
	./renders/check-board

.PHONY: transitions-review
transitions-review: renders/check-board
	./renders/check-board --pilot

.PHONY: transitions
transitions: renders/opening
	python3 -B storyboard/build.py
	./renders/opening --pilot

.PHONY: keyframes
keyframes: renders/keyframes
	python3 -B storyboard/keyframes.py

renders/keyframes: storyboard/keyframes.m $(RENDER_SOURCES)
	mkdir -p renders
	clang -O3 -fobjc-arc -framework AppKit -framework CoreText -framework CoreGraphics -framework Foundation -framework AVFoundation -framework CoreVideo -framework CoreMedia storyboard/keyframes.m -o $@

# Blue and gold review cut, independent of the study and chapter storyboard.
.PHONY: pearls
pearls: renders/pearls renders/pearls-join renders/pearls-check
	python3 -B storyboard/pearls/build.py $(SCENE)

renders/pearls: storyboard/pearls/render.m $(wildcard storyboard/pearls/*.h) $(RENDER_SOURCES)
renders/pearls-join: storyboard/pearls/join-frames.m
renders/pearls-check: storyboard/pearls/validate-frames.m
renders/pearls renders/pearls-join renders/pearls-check:
	mkdir -p renders
	clang -I. -O3 -Wno-deprecated-declarations -fobjc-arc -framework CoreText -framework CoreGraphics -framework Foundation -framework AVFoundation -framework CoreVideo -framework CoreMedia $< -o $@
