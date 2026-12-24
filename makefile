run:
	g++ main.cpp FunGambling.cpp -o main && ./main
test:
	g++ test/test.cpp FunGambling.cpp -o test/test_run && ./test/test_run
.PHONY: run test