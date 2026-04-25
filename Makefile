CXX = c++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -O3 -march=native
INCLUDES = -Iinclude

TEST_SRCS = $(wildcard tests/test_ex*.cpp)
EX_TARGETS = $(patsubst tests/test_ex%.cpp,ex%,$(TEST_SRCS))

all: $(EX_TARGETS)

ex%: tests/test_ex%.cpp include/*.hpp include/*.tpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< -o $@

test_all: all
	@for ex in $(EX_TARGETS); do \
		echo "Running $$ex..."; \
		./$$ex || exit 1; \
	done

fclean:
	rm -f ex[0-9][0-9]

re: fclean all

.PHONY: all clean re test_all
