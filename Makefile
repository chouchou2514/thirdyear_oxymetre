# // Rassil Asma & Prétot Cécilia 07/03/2025

%.o: %.c
	gcc -c $< -o $@
# créer tous les .o nécéssaires à partir des .c correspondants. Les .h sont implicitement compilés avec les .c


ox: fichiers.o affichage.o fir.o iir.o mesure.o main.c
	gcc $^ -o $@
# permet de compiler le projet ox à partir des .o et du main.c
# $^ reprend les fichiers .o cités à la ligne avant
# $@ reprend le nom de la target cité en début de ligne d'avant 

oxtest: fichiers.o affichage.o fir.o iir.o mesure.o autotests.o maintest.c
	gcc $^ -o $@
# permet de compiler le projet oxtest  à partir des .o, des autotests et du maintest.c

clean:
	rm *.o ox oxtest
#permet de clean ox et oxtest