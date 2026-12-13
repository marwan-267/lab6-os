lab6 :
	g++ -std=c++17 -O2 -Wall -Wextra -Werror *.cpp -o lab6

test : lab6
	bash run_tests.sh

clean :
	rm -f lab6