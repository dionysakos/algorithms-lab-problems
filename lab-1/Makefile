CXX      ?= g++
CXXFLAGS ?= -O2 -std=c++17 -Wall

.PHONY: all test test-mis test-sal clean

all: mis sal

mis: maxintvsum.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

sal: salaries.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# usage: make test-mis / make test-sal / make test
define RUN_TESTS
@pass=0; fail=0; \
for f in $(2)/input*.txt; do \
  i=$${f##*input}; i=$${i%.txt}; \
  if ./$(1) < $$f | diff -wq - $(2)/output$$i.txt >/dev/null; \
  then pass=$$((pass+1)); else fail=$$((fail+1)); echo "FAIL: $(2) test $$i"; fi; \
done; echo "$(2): $$pass passed, $$fail failed"
endef

test-mis: mis
	$(call RUN_TESTS,mis,maxintvsum)

test-sal: sal
	$(call RUN_TESTS,sal,salaries)

test: test-mis test-sal

clean:
	rm -f mis sal
