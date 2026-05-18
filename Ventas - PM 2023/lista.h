#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED

struct nodo{
    Pedido vipd;
    struct nodo *sig;
};

typedef struct nodo Nodo;

struct lista{
    Nodo *acc;
    Nodo *cur;
    Nodo *curaux;
};

typedef struct lista Lista;

void init_l(Lista *l)
{
    l->acc = NULL;
    l->cur = NULL;
    l->curaux = NULL;
}

void reset(Lista *l)
{
    l->cur = l->acc;
    l->curaux = l->acc;
}

void insert_lista(Lista *l, Pedido p)
{
Nodo *aux;
aux = (Nodo*)malloc(sizeof(Nodo));

if(l->cur == l->acc)
{
    l->acc = aux;
    aux->sig = l->cur;
    l->cur = l->acc;
    l->curaux = l->acc;
}

else
    {
        l->curaux->sig = aux;
        aux->sig = l->cur;
        l->cur = l->curaux->sig;
    }

    (l->cur)->vipd = p;
}

void supress_lista(Lista *l)
{
    if(l->cur==l->acc)
    {
        l->acc = l->cur->sig;
        free(l->cur);
        l->cur = l->acc;
        l->curaux = l->acc;
    }
    else
    {
        l->curaux->sig = l->cur->sig;
        free(l->cur);
        l->cur = l->curaux->sig;
    }
}

Pedido copy_lista(Lista l)
{
    return l.cur->vipd;
}

int isEmpty(Lista l)
{
    if(l.acc==NULL)
        return 1;
    else
        return 0;
}

int isFull(Lista l)                                  /* EN DUDA */
{
    Nodo *aux = (Nodo*)malloc(sizeof(Nodo));
    if(aux==NULL)
    {
        free((void*)aux);
        return 1;
    }
    else
    {
        free((void*)aux);
        return 0;
    }
}

int isOos(Lista l)
{
    if(l.cur == NULL)
        return 1;
    else
        return 0;
}

void forwards(Lista *l)
{
    l->curaux = l->cur;
    l->cur = (l->cur)->sig;
}

#endif // LISTA_H_INCLUDED
