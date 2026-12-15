#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mll.h"

typedef struct nodeBST *adrNode;
struct nodeBST {
    adrRepo repo;
    adrNode left;
    adrNode right;
};

void createTree(adrNode &root);
adrNode alokasiNode(adrRepo C);
void insertNode(adrNode &root, adrNode N);
adrNode searchByStar(adrNode root, int star);
adrNode searchNode(adrNode root, int star, string nama);
void tampilByStar(adrNode root, int star);
void deleteNode(adrNode &root, int star, string nama, bool &berhasil);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
adrNode minNode(adrNode root);
adrNode maxNode(adrNode root);
int heightTree(adrNode root);
int countNode(adrNode root);
void isiKanvasPohon(adrNode root, int baris, int kolom, int offset, char kanvas[][260], char jenis[][260]);
void tampilPohon(adrNode root, int level);

#endif
