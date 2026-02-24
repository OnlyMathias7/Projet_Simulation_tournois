CC = gcc
EXEC = prog

all : $(EXEC)

$(EXEC) : main.o lectureEcriture.o liste.o simulation.o Tableau.o 
	$(CC) -o $(EXEC) main.o lectureEcriture.o liste.o simulation.o Tableau.o 

main.o : main.c
	$(CC) -o main.o -c main.c

lectureEcriture.o : LectureEcritureFichier.c
	$(CC) -o lectureEcriture.o -c LectureEcritureFichier.c

liste.o : ListeEquipe.c
	$(CC) -o liste.o -c ListeEquipe.c

simulation.o : SimulationTournois.c
	$(CC) -o simulation.o -c SimulationTournois.c

Tableau.o : TableauThreads.c
	$(CC) -o Tableau.o -c TableauThreads.c

doxygen : $(EXEC)
	doxygen config_file

cleandoxygen : html latex
	rm -r html latex 

clean : 
	rm -rf *.o

cleanall: clean
	rm -rf $(EXEC)

zip : 
	zip ProjetOS.zip *.c *.h *.txt Makefile

cleanzip : 
	rm -rf *.zip