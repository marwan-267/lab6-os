# lab6-os
our repositry for submitiing lab 6 assignment in OS course

simulating the 8 policies for CPU Scheduling

this project is done by : 
*marwan mohamed* - *9223* /
*tasneem ashraf* - *9368* . 

## How to build the project : 
u have to get g++ compiler on your device first , the u can type in your terminal ( u have to be in project's dir ) " make " 
then u will have a bin file called lab 6 , if u wannna clean up the build , u can run " make clean "

## How to run? :
there are 2 ways , use the redirectionals or pipes " 
" ./lab6 < tests/testcases/01a-input.txt "
OR
" cat tests/testcases/01a-input.txt | ./lab6 "
## Testing
 
The provided test cases live in `tests/testcases/`. To run all of them : " make test "
 
To run only some of them, or to see the diff when one fails:
 
" bash run_tests.sh 07 "       # only tests starting with 07

OR

" bash run_tests.sh -v 07a "   # show the diff for failing tests
 
A test passes only if our output matches the expected file exactly.
