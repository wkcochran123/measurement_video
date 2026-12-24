preview: renders/opening
	./renders/opening

renders/opening: opening.m curves.h spectrum.h clock.h comparison.h study.h groups.h surface.h passage.h frinka.h waves.h rotation.h planes.h field.h rounding.h tube.h enclosure.h rite.h sphereRite.h foucault.h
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
