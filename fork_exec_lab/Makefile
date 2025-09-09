CC=gcc
CFLAGS=-Wall -Wextra -O2
all: ex1_basic_fork ex2_parent_child_grandchild ex3_two_children ex4_exec_ls myshell
ex1_basic_fork: ex1_basic_fork.c
	$(CC) $(CFLAGS) $< -o $@
ex2_parent_child_grandchild: ex2_parent_child_grandchild.c
	$(CC) $(CFLAGS) $< -o $@
ex3_two_children: ex3_two_children.c
	$(CC) $(CFLAGS) $< -o $@
ex4_exec_ls: ex4_exec_ls.c
	$(CC) $(CFLAGS) $< -o $@
myshell: ex5_myshell.c
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -f ex1_basic_fork ex2_parent_child_grandchild ex3_two_children ex4_exec_ls myshell
.PHONY: all clean
