#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME 50
#define MAX_INVENTORY 12

// Tipos 

typedef struct {
    char name[30];
    int health;
    int attack;
    int defense;
} Enemy;

typedef struct {
    char name[30];
    int healAmount;
} Potion;

typedef struct {
    char name[30];
    int bonusAttack;
    int bonusDefense;
    char rarity[16];
} Equipment;

typedef struct {
    char name[MAX_NAME];
    int level;
    int maxHealth;
    int health;
    int attack;
    int defense;
    int xp;
    int potionsCount;
    Potion inventory[MAX_INVENTORY];
    Equipment weapon;
    Equipment armor;
} Player;

// Prototipos 

void seed_rand(void);
void pause_enter(void);

void storyIntro(Player *p);
void showStatus(Player *p);
void levelUpIfNeeded(Player *p);

void addPotion(Player *p, const char *name, int heal);
void usePotion(Player *p);

void giveEquipment(Player *p, const char *ename, int atk, int def, const char *rarity);

void exploreWall(Player *p);
void exploreGarden(Player *p);

void battle(Player *p, Enemy e);
void rest(Player *p);

void exploreGlowRoom(Player *p, const char *intensity);
void postBattleChoices(Player *p, int *proceedToNext);

void castleRun(Player *p);

// Implementacoes utilitarias 

void seed_rand(void) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
}

void pause_enter(void) {
    printf("\nPressione ENTER para continuar...");
    while (getchar() != '\n') {}
}

//  Historia e Status 

void storyIntro(Player *p) {
    printf("Voce se aproxima do castelo envolto em neblina.\n");
    printf("Reza a lenda que o Rei Perdido aprisionou a princesa no coracao do castelo.\n");
    printf("Poucos retornaram. Esta e sua chance de mudar essa historia.\n\n");
    printf("Digite seu nome, aventureiro: ");
    if (fgets(p->name, sizeof(p->name), stdin) == NULL) {
        strncpy(p->name, "Aventureiro", sizeof(p->name)-1);
    }
    // remove newline 
    p->name[strcspn(p->name, "\n")] = '\0';
    if (strlen(p->name) == 0) strncpy(p->name, "Aventureiro", sizeof(p->name)-1);
    printf("\nBem-vindo, %s. Prepare-se.\n\n", p->name);
    pause_enter();
}

void showStatus(Player *p) {
    printf("\n--- STATUS ---\n");
    printf("Nome : %s\n", p->name);
    printf("Nivel: %d  XP: %d\n", p->level, p->xp);
    printf("Vida : %d/%d\n", p->health, p->maxHealth);
    printf("Ataque: %d  Defesa: %d\n", p->attack, p->defense);
    printf("Arma : %s (atk +%d) [%s]\n", p->weapon.name, p->weapon.bonusAttack, p->weapon.rarity);
    printf("Armadura: %s (def +%d) [%s]\n", p->armor.name, p->armor.bonusDefense, p->armor.rarity);
    printf("Pocoes: %d\n", p->potionsCount);
    if (p->potionsCount > 0) {
        for (int i = 0; i < p->potionsCount; ++i) {
            printf("  %d) %s (cura %d)\n", i+1, p->inventory[i].name, p->inventory[i].healAmount);
        }
    }
    printf("---------------\n");
}

// sobe de nivel quando xp acumula; jogador escolhe atributo 
void levelUpIfNeeded(Player *p) {
    while (p->xp >= 100) {
        p->xp -= 100;
        p->level++;
        p->maxHealth += 20;
        p->health = p->maxHealth;
        printf("\n*** LEVEL UP! Voce chegou ao nivel %d! ***\n", p->level);
        printf("Escolha um atributo para melhorar:\n");
        printf("1 - +10 ataque\n");
        printf("2 - +20 vida maxima\n");
        printf("3 - +5 defesa\n");
        printf("Escolha: ");
        int c;
        if (scanf("%d", &c) != 1) { while(getchar()!='\n'); c = 1; }
        if (c == 1) { p->attack += 10; printf("Ataque aumentado!\n"); }
        else if (c == 2) { p->maxHealth += 20; p->health = p->maxHealth; printf("Vida maxima aumentada!\n"); }
        else { p->defense += 5; printf("Defesa aumentada!\n"); }
        pause_enter();
    }
}

// Pocoes / Inventario 

void addPotion(Player *p, const char *name, int heal) {
    if (p->potionsCount >= MAX_INVENTORY) {
        printf("Inventario de pocoes cheio. Nao foi possivel pegar %s.\n", name);
        return;
    }
    strncpy(p->inventory[p->potionsCount].name, name, sizeof(p->inventory[p->potionsCount].name)-1);
    p->inventory[p->potionsCount].healAmount = heal;
    p->potionsCount++;
    printf("Voce encontrou: %s (cura %d)\n", name, heal);
}

void usePotion(Player *p) {
    if (p->potionsCount == 0) {
        printf("Voce nao possui pocao.\n");
        return;
    }
    showStatus(p);
    printf("\nEscolha a pocao para usar (numero) ou 0 para cancelar: ");
    int idx;
    if (scanf("%d", &idx) != 1) { while(getchar()!='\n'); printf("Entrada invalida.\n"); return; }
    if (idx == 0) return;
    if (idx < 1 || idx > p->potionsCount) { printf("Escolha invalida.\n"); return; }
    int heal = p->inventory[idx-1].healAmount;
    p->health += heal;
    if (p->health > p->maxHealth) p->health = p->maxHealth;
    printf("Voce usou %s e recuperou %d de vida. Vida atual: %d/%d\n", p->inventory[idx-1].name, heal, p->health, p->maxHealth);
    // remover pocao do inventario 
    for (int i = idx-1; i < p->potionsCount-1; ++i) p->inventory[i] = p->inventory[i+1];
    p->potionsCount--;
}

//  Equipamentos 

void giveEquipment(Player *p, const char *ename, int atk, int def, const char *rarity) {
    if (atk > 0) {
        strncpy(p->weapon.name, ename, sizeof(p->weapon.name)-1);
        p->weapon.bonusAttack = atk;
        strncpy(p->weapon.rarity, rarity, sizeof(p->weapon.rarity)-1);
        p->attack += atk;
        printf("Voce ganhou arma: %s (+%d ataque) [%s]\n", ename, atk, rarity);
    } else {
        strncpy(p->armor.name, ename, sizeof(p->armor.name)-1);
        p->armor.bonusDefense = def;
        strncpy(p->armor.rarity, rarity, sizeof(p->armor.rarity)-1);
        p->defense += def;
        printf("Voce ganhou armadura: %s (+%d defesa) [%s]\n", ename, def, rarity);
    }
}

// Exploracao: Muralha e Jardim 

void exploreWall(Player *p) {
    printf("\nVoce sobe nas muralhas. O vento corta seu rosto.\n");
    int r = rand() % 100;
    if (r < 60) {
        // maior chance de arma comum/razoavel 
        giveEquipment(p, "Espada dos Antigos", 20, 0, "raro");
    } else {
        giveEquipment(p, "Armadura dos Guerreiros", 0, 12, "raro");
    }
    pause_enter();
}

void exploreGarden(Player *p) {
    printf("\nVoce passeia pelo jardim enevoado; ha frascos nas ruinas.\n");
    for (int i = 0; i < 3; ++i) {
        int r = rand() % 100;
        if (r < 50) addPotion(p, "Pocao Pequena", 25);
        else if (r < 85) addPotion(p, "Pocao Media", 45);
        else addPotion(p, "Pocao Grande", 80);
    }
    // pequena chance de elixir completo 
    if ((rand() % 100) < 6) addPotion(p, "Elixir Lendario", p->maxHealth);
    pause_enter();
}

/* ---- Batalhas ----
   Regras:
   - jogador escolhe: atacar, usar pocao ou tentar fugir (fuga falha)
   - uso de pocao consome a acao (inimigo ainda ataca nesse turno)
*/

void battle(Player *p, Enemy e) {
    printf("\n>>> Um %s aparece! <<<\n", e.name);
    // copia valores do inimigo localmente para manipular hp 
    int enemyHP = e.health;
    while (p->health > 0 && enemyHP > 0) {
        printf("\n%s: Vida %d/%d  |  %s: Vida %d\n", p->name, p->health, p->maxHealth, e.name, enemyHP);
        printf("Acoes: 1-Ataque  2-Usar pocao  3-Status\nEscolha: ");
        int action;
        if (scanf("%d", &action) != 1) { while(getchar()!='\n'); action = 3; }
        if (action == 1) {
            int dano = (p->attack) - (e.defense / 2);
            if (dano < 0) dano = 0;
            enemyHP -= dano;
            printf("Voce atacou e causou %d de dano.\n", dano);
        } else if (action == 2) {
            usePotion(p);
        } else {
            showStatus(p);
            continue;
        }

        if (enemyHP <= 0) {
            printf("Voce venceu %s!\n", e.name);
            p->xp += 50;
            levelUpIfNeeded(p);
            pause_enter();
            return;
        }

        // inimigo ataca 
        int danoInimigo = e.attack - (p->defense / 2);
        if (danoInimigo < 0) danoInimigo = 0;
        p->health -= danoInimigo;
        printf("%s ataca e causa %d de dano. Sua vida: %d/%d\n", e.name, danoInimigo, p->health, p->maxHealth);

        if (p->health <= 0) {
            printf("Voce foi derrotado por %s...\n", e.name);
            printf("FIM DE JOGO.\n");
            exit(0);
        }
    }
}

// descanso: restaura vida totalmente 
void rest(Player *p) {
    p->health = p->maxHealth;
    printf("\nVoce decide descansar e recuperar todas as forcas. Vida restaurada: %d/%d\n", p->health, p->maxHealth);
    pause_enter();
}

/* ---- Salas com brilho (glow room) ----
   intensity: "pequeno", "medio", "grande"
   - define chance de aparecer um inimigo e raridade do item
   - se batalha ocorre, e simples inimigo; se nao, pode ter equipamento (arma ou armadura) ou pocaos
*/

void exploreGlowRoom(Player *p, const char *intensity) {
    int chanceBattle = 0;
    int bonus = 0;
    const char *rarity = "comum";

    if (strcmp(intensity, "pequeno") == 0) {
        chanceBattle = 20; bonus = 8; rarity = "comum";
    } else if (strcmp(intensity, "medio") == 0) {
        chanceBattle = 40; bonus = 18; rarity = "raro";
    } else { 
        chanceBattle = 60; bonus = 30; rarity = "epico";
    }

    printf("\nVoce entra numa sala onde um brilho %s chama atencao...\n", intensity);
    int r = rand() % 100;
    if (r < chanceBattle) {
        printf("Algo acorda na sala! Prepare-se para combater.\n");
        Enemy e;
        snprintf(e.name, sizeof(e.name), "Guardiao do Brilho");
        e.health = 80 + bonus * 2;
        e.attack = 18 + bonus/2;
        e.defense = 6 + bonus/4;
        battle(p, e);
        // pos-batalha: pequena chance de drop extra 
        if ((rand() % 100) < 30) {
            addPotion(p, "Pocao Media", 45);
            printf("Voce encontrou uma pocao enquanto revirava os destrocos.\n");
        }
    } else {
        // encontrou item em vez de batalhar 
        int pick = rand() % 3;
        if (pick == 0) {
            char ename[40];
            snprintf(ename, sizeof(ename), "Espada %s", rarity);
            giveEquipment(p, ename, bonus, 0, rarity);
        } else if (pick == 1) {
            char aname[40];
            snprintf(aname, sizeof(aname), "Armadura %s", rarity);
            giveEquipment(p, aname, 0, bonus/2, rarity);
        } else {
            /* pocaos melhores quanto maior o brilho */
            if (strcmp(intensity,"pequeno")==0) addPotion(p, "Pocao Pequena", 30);
            else if (strcmp(intensity,"medio")==0) addPotion(p, "Pocao Media", 50);
            else addPotion(p, "Pocao Grande", 90);
        }
    }
    pause_enter();
}

/* ---- Depois de vencer um inimigo dentro do castelo
   o jogador escolhe o que quer fazer: descansar, explorar sala brilho, ou seguir para proxima batalha.
   proceedToNext é setado para 1 se o jogador optar por seguir.
*/

void postBattleChoices(Player *p, int *proceedToNext) {
    *proceedToNext = 0;
    while (1) {
        printf("\nO que deseja fazer agora?\n");
        printf("1 - Descansar e recuperar todas as forcas\n");
        printf("2 - Explorar sala com brilho pequeno (menos risco, itens comuns)\n");
        printf("3 - Explorar sala com brilho medio (mais risco, itens melhores)\n");
        printf("4 - Explorar sala com brilho grande (maior risco, itens fortes)\n");
        printf("5 - Seguir para a proxima batalha\n");
        printf("6 - Ver status\n");
        printf("Escolha: ");
        int c;
        if (scanf("%d", &c) != 1) { while(getchar()!='\n'); c = 6; }
        if (c == 1) { rest(p); return; }
        else if (c == 2) { exploreGlowRoom(p, "pequeno"); }
        else if (c == 3) { exploreGlowRoom(p, "medio"); }
        else if (c == 4) { exploreGlowRoom(p, "grande"); }
        else if (c == 5) { *proceedToNext = 1; return; }
        else if (c == 6) { showStatus(p); }
        else { printf("Opcao invalida.\n"); }
        // apos explorar, loop volta pra permitir mais acoes ate decidir seguir 
    }
}

// Execucao do castelo: sequencia das 4 batalhas principais e opcoes entre cada uma 

void castleRun(Player *p) {
    Enemy enemies[4];
    strncpy(enemies[0].name, "Zumbi", sizeof(enemies[0].name)-1); enemies[0].health = 110; enemies[0].attack = 14; enemies[0].defense = 5;
    strncpy(enemies[1].name, "Esqueleto", sizeof(enemies[1].name)-1); enemies[1].health = 130; enemies[1].attack = 18; enemies[1].defense = 7;
    strncpy(enemies[2].name, "Goblin", sizeof(enemies[2].name)-1); enemies[2].health = 150; enemies[2].attack = 22; enemies[2].defense = 9;
    strncpy(enemies[3].name, "Arauto das Sombras", sizeof(enemies[3].name)-1); enemies[3].health = 200; enemies[3].attack = 30; enemies[3].defense = 13;

    printf("\nVoce empurra as portas do castelo. O corredor ate a sala do trono aguarda.\n");
    pause_enter();

    for (int i = 0; i < 4; ++i) {
        printf("\nAvancando pelo castelo... voce sente a presenca de %s.\n", enemies[i].name);
        pause_enter();
        battle(p, enemies[i]);

        // apos vitoria, dar escolhas 
        int goNext = 0;
        postBattleChoices(p, &goNext);
        if (!goNext) {
            /* jogador optou por nao seguir imediatamente; o loop permite escolher novamente
               quando ele optar por prosseguir, o nextAction setara goNext=1 e o loop segue */
            printf("\nQuando estiver pronto, escolha 'Seguir para a proxima batalha' no menu.\n");
            pause_enter();

            // re-executa postBattleChoices ate ele decidir seguir 
            while (!goNext) {
                postBattleChoices(p, &goNext);
            }
        }
        // segue para proxima batalha 
    }

    // apos derrotar os 4, narrativa e boss final (Rei Perdido) 
    printf("\nVoce chega a ante-sala do trono. Portas pesadas abrem-se aos poucos...\n");
    pause_enter();

    // opcao narrativa antes da batalha final: enigma / escolha moral 
    printf("No limiar da sala do trono voce encontra um altar com dois simbolos:\n");
    printf("1 - Tocar o simbolo da misericordia (pode enfraquecer o boss, risco desconhecido)\n");
    printf("2 - Avancar de imediato (confronto direto)\n");
    printf("Escolha: ");
    int preChoice;
    if (scanf("%d", &preChoice) != 1) { while(getchar()!='\n'); preChoice = 2; }
    if (preChoice == 1) {
        int r = rand() % 100;
        if (r < 65) {
            printf("Uma luz envolve o corredor. O poder do Rei Perdido parece atenuado.\n");

            // aplicar penalidade ao boss: reduce attack/defense in final battle 

        } else {
            printf("O altar reage e uma sombra ataca brevemente. Voce sofre dano mas algo se quebra no altar.\n");
            int dano = 20 + rand()%11;
            p->health -= dano;
            if (p->health < 1) p->health = 1;
            printf("Voce sofreu %d de dano, vida agora %d/%d\n", dano, p->health, p->maxHealth);
        }
    } else {
        printf("Voce decide nao interagir com o altar e avanca para o trono.\n");
    }
    pause_enter();

    // batalha final 
    Enemy boss;
    strncpy(boss.name, "Rei Perdido", sizeof(boss.name)-1);
    boss.health = 320;
    boss.attack = 42;
    boss.defense = 18;

    // se tocou altar e teve sucesso, reduzir boss 
    if (preChoice == 1) {
        int r = rand() % 100;
        if (r < 65) {
            boss.attack -= 8;
            boss.defense -= 6;
            if (boss.attack < 10) boss.attack = 10;
            if (boss.defense < 0) boss.defense = 0;
            printf("\nO poder do Rei Perdido esta enfraquecido graças ao altar.\n");
            pause_enter();
        }
    }

    printf("\nA sala do trono ecoa. O Rei Perdido se ergue, sombrio e imponente.\n");
    pause_enter();
    battle(p, boss);

    // finalizacao 
    printf("\nCom o derradeiro golpe, o Rei Perdido cai. As correntes que prendiam a princesa se desfazem.\n");
    printf("A princesa olha para voce, grata. Voce libertou o reino.\n");
    printf("\n*** FIM DE JOGO - PARABENS, %s! ***\n", p->name);
}

// main: menu principal e integracao de tudo 

int main(void) {
    seed_rand();

    Player player;
    memset(&player, 0, sizeof(player));
    // inicializacao padrao 
    strncpy(player.weapon.name, "Espada Enferrujada", sizeof(player.weapon.name)-1);
    player.weapon.bonusAttack = 0;
    strncpy(player.weapon.rarity, "comum", sizeof(player.weapon.rarity)-1);
    strncpy(player.armor.name, "Veste Rasgada", sizeof(player.armor.name)-1);
    player.armor.bonusDefense = 0;
    strncpy(player.armor.rarity, "comum", sizeof(player.armor.rarity)-1);

    player.level = 1;
    player.maxHealth = 100;
    player.health = 100;
    player.attack = 22; // base + arma(0) 
    player.defense = 8; // base + armadura(0) 
    player.xp = 0;
    player.potionsCount = 0;

    storyIntro(&player);

    int wallExplored = 0;
    int gardenExplored = 0;

    while (1) {
        printf("\n=== MENU ===\n");
        printf("1 - Explorar muralha (obter equipamentos) %s\n", wallExplored ? "[ja explorada]" : "");
        printf("2 - Explorar jardim (obter pocoes) %s\n", gardenExplored ? "[ja explorado]" : "");
        printf("3 - Entrar no castelo (iniciar desafio)\n");
        printf("4 - Ver status\n");
        printf("5 - Sair\n");
        printf("Escolha: ");
        int opt;
        if (scanf("%d", &opt) != 1) { while(getchar()!='\n'); opt = 4; }
        if (opt == 1) {
            if (wallExplored) { printf("Voce ja explorou as muralhas.\n"); pause_enter(); }
            else { exploreWall(&player); wallExplored = 1; }
        } else if (opt == 2) {
            if (gardenExplored) { printf("Voce ja explorou o jardim.\n"); pause_enter(); }
            else { exploreGarden(&player); gardenExplored = 1; }
        } else if (opt == 3) {
            castleRun(&player);
            break;
        } else if (opt == 4) {
            showStatus(&player);
            pause_enter();
        } else if (opt == 5) {
            printf("Voce decide abandonar a jornada. Ate a proxima.\n");
            break;
        } else {
            printf("Opcao invalida.\n");
            pause_enter();
        }
    }

    return 0;
}