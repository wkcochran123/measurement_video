preview: renders/opening
	./renders/opening

renders/opening: opening.m curves.h spectrum.h clock.h comparison.h study.h groups.h surface.h passage.h
	mkdir -p renders
	clang -O3 -fobjc-arc -framework CoreText -framework CoreGraphics -framework Foundation -framework AVFoundation -framework CoreVideo -framework CoreMedia opening.m -o $@

loop: renders/opening
	./renders/opening --loop

surface: renders/opening
	./renders/opening --surface

track: renders/opening
	./renders/opening --track

master: renders/Measurement-master.mp4

renders/fabric-v3.mp4: renders/opening
	./renders/opening

renders/Measurement-master.mp4: renders/fabric-v3.mp4 master.py
	python3 master.py
