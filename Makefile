main:
	gcc -g main.c display.c variables.c handle_input.c log.c hop.c reveal.c proclore.c seek.c system_calls.c iMan.c activities.c neonate.c pipe_redirect.c bgfg.c

clean:
	rm a.out

run:
	gcc -g main.c display.c variables.c handle_input.c log.c hop.c reveal.c proclore.c seek.c system_calls.c iMan.c activities.c neonate.c pipe_redirect.c bgfg.c
	./a.out