.PHONY: all compile permissions run clean

FILENAME = exampleFile.txt

all: run

compile: main.c
		@gcc main.c -o main

permissions: compile
		@chmod +x main
		

run: permissions $(FILENAME)
		@echo "------------------------result---------------------------"
		@./main $(FILENAME)
		@echo "---------------------------------------------------------"
		

clean: 
	@rm -f main
