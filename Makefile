all: picalc_dispatcher picalc_worker picalc_gatherer picalc_fifos

picalc_dispatcher: picalc_dispatcher.o picalc_agents.o picalc_pipes.h integrate.o integrate.h f1.o f.h
	cc picalc_dispatcher.o picalc_agents.o integrate.o f1.o -o picalc_dispatcher

picalc_worker: picalc_worker.o picalc_agents.o picalc_pipes.h integrate.o integrate.h f1.o f.h
	cc picalc_worker.o picalc_agents.o integrate.o f1.o -o picalc_worker

picalc_gatherer: picalc_gatherer.o picalc_agents.o picalc_pipes.h integrate.o integrate.h f1.o f.h
	cc picalc_gatherer.o picalc_agents.o integrate.o f1.o -o picalc_gatherer

picalc_fifos: picalc_fifos.o
	cc picalc_fifos.o -o picalc_fifos

run_fifos: all
	./picalc_fifos
	./picalc_gatherer &
	./picalc_worker &
	./picalc_worker &
	./picalc_dispatcher

clean:
	rm -f picalc_dispatcher picalc_worker picalc_gatherer picalc_fifos *.o
