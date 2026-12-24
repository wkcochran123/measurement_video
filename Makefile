preview: renders/opening
	./renders/opening

renders/opening: opening.m
	mkdir -p renders
	clang -O3 -fobjc-arc -framework Foundation -framework AVFoundation -framework CoreVideo -framework CoreMedia opening.m -o $@
