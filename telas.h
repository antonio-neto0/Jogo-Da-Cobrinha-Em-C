#ifndef TELAS_H
#define TELAS_H

#include <stdio.h>

void tela_ini()
{
    printf("%s\n", "     #### #   #  ###  #   # #####     ###   ###  #   # ##### ");
    printf("%s\n", "    #     ##  # #   # #  #  #        #     #   # ## ## #     ");
    printf("%s\n", "     ###  # # # ##### ###   ####     #  ## ##### # # # ####  ");
    printf("%s\n", "        # #  ## #   # #  #  #        #   # #   # #   # #     ");
    printf("%s\n", "    ####  #   # #   # #   # #####     ###  #   # #   # ##### ");

    printf("%s\n", "                              .  .               ");
    printf("%s\n", "                              -==:              ");
    printf("%s\n", "                              .+:                ");
    printf("%s\n", "                           =####-                ");
    printf("%s\n", "                          -#####%-               ");
    printf("%s\n", "                         :#*+##+*%:              ");
    printf("%s\n", "                          -##**##-               ");
    printf("%s\n", "                           :%##%#                ");
    printf("%s\n", "                         .::#**##                ");
    printf("%s\n", "                      :+##**###%                 ");
    printf("%s\n", "                     +**#####=:                  ");
    printf("%s\n", "                    :*#*#*.                      ");
    printf("%s\n", "                    :*####*==*****-:.            ");
    printf("%s\n", "                     :*#***###**###%#-           ");
    printf("%s\n", "                       :+*++*+-=+##**#=          ");
    printf("%s\n", "                                 .##*##.         ");
    printf("%s\n", "                                .+#####.         ");
    printf("%s\n", "                          .---**%#***#:           ");
    printf("%s\n", "                       .+#*###*+####*.            ");
    printf("%s\n", "                      :####*#%%#=-..              ");
    printf("%s\n", "                      ***##-.                    ");
    printf("%s\n", "                      ##*#%*-                    ");
    printf("%s\n", "                      :*##**###**#%*.            ");
    printf("%s\n", "                        -+%#*##*###+*+           ");
    printf("%s\n", "                                 -####-          ");
    printf("%s\n", "                                .:#*##:          ");
    printf("%s\n", "                             .=####*+             ");
    printf("%s\n", "                            +###+=.               ");
    printf("%s\n", "                           :*%=                   ");
    printf("%s\n", "                            :*#:                  ");
    printf("%s\n", "                              :-                  ");
}

void tela_fim_jogo()
{
printf("%s\n", "#####  ###  #   # #####     ###  #   # ##### ####  #");
printf("%s\n", "#     #   # ## ## #        #   # #   # #     #   # #");
printf("%s\n", "#  ## ##### # # # ####     #   # #   # ####  ####  #");
printf("%s\n", "#   # #   # #   # #        #   #  # #  #     #  #   ");
printf("%s\n", " ###  #   # #   # #####     ###    #   ##### #   # #");
}

void tela_venceu()
{
    printf("%s\n", "#   #  ###   ###  #####    #   # ##### #   #  ###  ##### #   # #");
    printf("%s\n", "#   # #   # #     #        #   # #     ##  # #     #     #   # #");
    printf("%s\n", "#   # #   # #     ####     #   # ####  # # # #     ####  #   # #");
    printf("%s\n", " # #  #   # #     #         # #  #     #  ## #     #     #   #");
    printf("%s\n", "  #    ###   ###  #####      #   ##### #   #  ###  #####  ###  #");
}

void tela_3(){
    printf("%s\n", "####");
    printf("%s\n", "    #");
    printf("%s\n", " ###");
    printf("%s\n", "    #");
    printf("%s\n", "####");
}

void tela_2(){
    printf("%s\n", " ###");
    printf("%s\n", "#   #");
    printf("%s\n", "   #");
    printf("%s\n", "  #");
    printf("%s\n", "#####");
}

void tela_1(){
    printf("%s\n", "  #");
    printf("%s\n", " ##");
    printf("%s\n", "  #");
    printf("%s\n", "  #");
    printf("%s\n", " ###");
}


void tela_apresentacao()
{
    printf("Este eh o Jogo Da Cobrinha (Snake Game). Seu objetivo e comer o maximo de macas (@) possivel, mas cuidado: caso voce bata nos limites do tabuleiro ou em voce mesmo, voce perde.\n");
    printf("Ao longo da sua gameplay, irao aparecer frutas especiais ($), que fazem seu personagem mudar de direcao quando forem comidas\n\n");
    printf("Voce tera 3 tentativas para bater seu record.\n\n");
    printf("Para direcionar seu personagem, voce usara os seguintes comandos:\n\n");
    printf("w -> para cima\n");
    printf("s -> para tras\n");
    printf("a -> para a direita\n");
    printf("d -> para a esquerda\n");
    printf("\n");
    printf("\n");
    printf("Bom jogo!!!");
    printf("\n\n");
    printf("Desenvolvido por Antonio Neto\n");
}


void tela_vel()
{
    printf("Agora, decida qual nivel voce quer jogar!\n\n");
    printf("Facil -> Digite 1\n");
    printf("Medio -> Digite 2\n");
    printf("Dificil -> Digite 3\n");
    
}
#endif