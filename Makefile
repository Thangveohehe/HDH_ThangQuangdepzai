CC = gcc
CFLAGS = -Wall -Wextra -g -I.

TARGET = test

OBJ = main.o \
      parser/parser.o \
      builtin/builtin.o \
      builtin/cd.o \
      builtin/pwd.o \
      builtin/echo.o \
      builtin/export.o \
      builtin/unset.o \
      builtin/set.o \
      exec/exec_cmd.o\
	io/redirection.o \
      io/pipe.o\
      signal/signal_handler.o\
      builtin/jobs.o\
      job/job.o\
      parser/single_quote.o\
      parser/double_quote.o\
      parser/backtick_quote.o\
      parser/expansion.o


$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
