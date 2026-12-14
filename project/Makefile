 #.DEFAULT_GOAL := help
#help:
#@findstr -E '[a-zA-Z\.\-]+:.*?@ .*$$' $(MAKEFILE_LIST)|  | awk 'BEGIN {FS = ":.*?@ "}; {printf "\033[36m%-30s\033[0m %s\n", $$1, $$2}'
EXECPATH=./bin


INCPATH=./include

OBJPATH=./obj

OBJS := main.o functions.o Entity.o
OUTPUT := progetto

CPP := g++
CFLAGS=-g -Wall -I$(INCPATH)

all: buildall $(OUTPUT) clean execute
buildall:
#@echo "****** Invoking tstlib/makefile"
#(cd part1; make)
	@echo "****** $(OUTPUT)
progetto: $(OBJS)
	@echo $@
	@echo Linking...
	$(CPP) $(CFLAGS) $(OBJS) -o $(OUTPUT)
.cpp.o:
	@echo current target: $@
	@echo compiling... $* 
	$(CPP) $(CFLAGS) -c $<
clean:
	@echo current target: $@
	del *.o
makedir:
	@echo current target: $@
	@echo "Creating directories"...
	mkdir bin
	mkdir include
	mkdir objs
getobj:
	@echo current target: $@
	-mv $(OBJPATH)/*.o . 2>/dev/null

putobj:
	@echo current target: $@
	-mv *.o $(OBJPATH) 2>/dev/null
 #make -f nomeMakefile
execute:
	./$(OUTPUT)
 # This one is used for housekepping
cleanall:
	@echo current target: $@
	-rm -f app
	-rm -f $(OBJPATH)/*.o
	-rm -f $(INSTPATH)
#name of the current dependency without extension