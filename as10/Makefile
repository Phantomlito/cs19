cs19s25as10: good.o grove.o rat.o sang.o temper.o yes.o
	g++ good.o grove.o rat.o sang.o temper.o yes.o -o cs19s25as10 -lncurses
good.o: good.cpp window.h three.h queen.h savage.h
	g++ -Wall -Wextra -pedantic -c good.cpp -std=c++23
grove.o: grove.cpp sandwich.h window.h savage.h queen.h
	g++ -Wall -Wextra -pedantic -c grove.cpp -std=c++23
rat.o: rat.cpp queen.h
	g++ -Wall -Wextra -pedantic -c rat.cpp -std=c++23
sang.o: sang.cpp savage.h queen.h
	g++ -Wall -Wextra -pedantic -c sang.cpp -std=c++23
temper.o: temper.cpp sandwich.h  window.h savage.h queen.h
	g++ -Wall -Wextra -pedantic -c temper.cpp -std=c++23
yes.o: yes.cpp window.h three.h queen.h savage.h
	g++ -Wall -Wextra -pedantic -c yes.cpp -std=c++23
clean: 
	rm -f good.o grove.o rat.o sang.o temper.o yes.o cs19s25as10
