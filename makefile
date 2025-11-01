CC = gcc
ROOT = $(CURDIR)
OUTDIR = $(ROOT)/build
CFLAGS = -MMD -mwindows -Wall -Wextra -g -I$(ROOT)/dependencies/glew-install/include \
	 -I$(ROOT)/dependencies/glfw-install/include \
	 -I$(ROOT)/render -I$(ROOT)/input/ -I$(ROOT)/physics/ -I$(ROOT)/objects/ \
	 -I$(ROOT)/game_logic/ -I$(ROOT)/animation/ -I$(ROOT)/sound/ -I$(ROOT)/dependencies/ 
LDFLAGS = -g -mwindows -L$(ROOT)/dependencies/glew-install/lib -L$(ROOT)/dependencies/glfw-install/lib \
	  -lglew32  -lglfw3 -lopengl32 -lwinmm -lgdi32 -luser32 -lshell32
EXE = abdv

SRC = $(wildcard $(ROOT)/src/*.c) 
RENDER = $(wildcard $(ROOT)/render/*.c)
INPUT = $(wildcard $(ROOT)/input/*.c)
PHYSICS = $(wildcard $(ROOT)/physics/*.c)
OBJECTS = $(wildcard $(ROOT)/objects/*.c)
GAMELOGIC = $(wildcard $(ROOT)/game_logic/*.c)
ANIMATION = $(wildcard $(ROOT)/animation/*.c)
SOUND = $(wildcard $(ROOT)/sound/*.c)
OUT =  $(SRC:$(ROOT)/src/%.c=$(OUTDIR)/%.o) $(RENDER:$(ROOT)/render/%.c=$(OUTDIR)/%.o) \
	$(INPUT:$(ROOT)/input/%.c=$(OUTDIR)/%.o) $(PHYSICS:$(ROOT)/physics/%.c=$(OUTDIR)/%.o) \
	$(OBJECTS:$(ROOT)/objects/%.c=$(OUTDIR)/%.o) $(GAMELOGIC:$(ROOT)/game_logic/%.c=$(OUTDIR)/%.o) \
	$(ANIMATION:$(ROOT)/animation/%.c=$(OUTDIR)/%.o) $(SOUND:$(ROOT)/sound/%.c=$(OUTDIR)/%.o)
DEP = $(SRC:$(ROOT)/%.c=$(OUTDIR)/%.d) $(RENDER:$(ROOT)/%.c=$(OUTDIR)/%.d) \
	$(INPUT:$(ROOT)/%.c=$(OUTDIR)/%.d) $(PHYSICS:$(ROOT)/physics/%.c=$(OUTDIR)/%.d) \
	$(OBJECTS:$(ROOT)/objects/%.c=$(OUTDIR)/%.d) $(GAMELOGIC:$(ROOT)/game_logic/%.c=$(OUTDIR)/%.d) \
	$(ANIMATION:$(ROOT)/animation/%.c=$(OUTDIR)/%.d) $(SOUND:$(ROOT)/sound/%.c=$(OUTDIR)/%.d)

.PHONY: run
run: $(OUTDIR) assets $(OUTDIR)/glew32.dll $(OUTDIR)/$(EXE).exe
	cd $(OUTDIR); $(EXE).exe

.PHONY: debug
debug: $(OUTDIR) assets $(OUTDIR)/glew32.dll $(OUTDIR)/$(EXE).exe
	cd $(OUTDIR); gdb $(EXE).exe

.PHONY: clean
clean:
	rm -rf $(OUTDIR)

.PHONY: install
install: 
	mkdir install
	cp $(OUTDIR)/$(EXE).exe install
	cp $(ROOT)/dependencies/glew-install/bin/glew32.dll install
	cp $(ROOT)/assets/* install


$(OUTDIR)/$(EXE).exe: assets $(OUTDIR)/glew32.dll $(OUT) $(OUTDIR)
	echo $(OUT)
	$(CC) $(OUT) $(LDFLAGS) -o $@

$(OUTDIR)/%.o: $(ROOT)/src/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/render/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/input/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/physics/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/objects/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/game_logic/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/animation/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/%.o: $(ROOT)/sound/%.c
	$(CC) $(CFLAGS) -c $< -o $@
-include $(DEP)

$(OUTDIR)/glew32.dll: $(OUTDIR)
	cp $(ROOT)/dependencies/glew-install/bin/glew32.dll $(OUTDIR)

.PHONY: assets
assets: $(OUTDIR)
	cp -f $(ROOT)/assets/* $(OUTDIR)

$(OUTDIR):
	mkdir $@
