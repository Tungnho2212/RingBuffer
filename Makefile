CC = gcc
CXX = g++
CFLAGS = -Iinclude -fprofile-arcs -ftest-coverage -pthread
CXXFLAGS = -Iinclude -fprofile-arcs -ftest-coverage -pthread
LDFLAGS = -lgtest -lgtest_main -lpthread -fprofile-arcs -ftest-coverage

LIB_NAME = libringbuffer.a
TEST_EXE = run_tests
SRC = src/ringbuffer.c
OBJ = src/ringbuffer.o
TEST_SRC = tests/test_main.cpp

all: $(LIB_NAME) $(TEST_EXE)

$(LIB_NAME): $(OBJ)
	ar rcs $@ $^

src/ringbuffer.o: $(SRC)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_EXE): $(TEST_SRC) $(LIB_NAME)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

test: $(TEST_EXE)
	./$(TEST_EXE)

coverage: test
	lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
	genhtml coverage.info --output-directory coverage_report

clean:
	rm -f src/*.o *.a $(TEST_EXE) *.gcda *.gcno coverage.info
	rm -rf coverage_report
