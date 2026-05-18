#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <time.h>
#define MAX 100
#include "combo.h"
#include "pedido.h"
#include "lista.h"

/**INIT**/
void inits(Pedido *p, Combo c[], Lista *l, FILE *fp1)    /** CARGA DE VALORES DE LOS COMBOS **/
{
    int i, auxint;
    char auxchar[MAX];

    init_c(c);
    init_p(p);
    init_l(l);

    for(i=0; i<10; i++)
    {
        fscanf(fp1, "%d\n", &auxint);
        set_id_combo(&c[i], auxint);

        fscanf(fp1,"%[^\n]s\n", auxchar);
        set_descripcion(&c[i], auxchar);
        fflush(stdin);

        fscanf(fp1,"%d\n", &auxint);
        set_stock(&c[i], auxint);

        fscanf(fp1,"%d\n", &auxint);
        set_precio_u(&c[i], auxint);

        fscanf(fp1,"%d\n", &auxint);
        set_descuento(&c[i], auxint);

        fscanf(fp1, "%s", auxchar);
        fflush(stdin);
    }
}


/******************************FUNCIONES AUXILIARES***************************************/

/**MOSTRAR LISTA COMPLETA**/
void mostrar_lista(Lista l)
{
    reset(&l);

    while(isOos(l)==0)
    {
        int i;

        printf("Nombre y Apellido: %s\n", get_nombre(copy_lista(l)));
        printf("ID Pedido: %s\n", get_ID_pedido(copy_lista(l)));
        printf("Cod. Vendedor: %d\n", get_codigo_vendedor(copy_lista(l)));

        for(i=0; i<10; i++)
        {
            if(get_cant_combos(copy_lista(l), i)!=0)
            printf("Combo %d: %d\n", i, get_cant_combos(copy_lista(l), i));
        }

        printf("Forma de Pago: %d\n", get_forma_pago(copy_lista(l)));
        printf("Subtotal: %.2f\n", get_subtotal(copy_lista(l)));
        printf("Lugar Consumo: %d\n", get_lugar_consumo(copy_lista(l)));
        printf("Monto Total: %.2f\n", get_monto(copy_lista(l)));
        printf("Dia: %d\n", get_dia(copy_lista(l)));
        printf("Mes: %d\n", get_mes(copy_lista(l)));
        printf("Anio: %d\n", get_anio(copy_lista(l)));
        printf("Entregado: %d\n", get_entregado(copy_lista(l)));
        printf("\n------------------------------------\n\n");

        forwards(&l);

    }
}


/*********************************FUNCIONES***********************************************/

/**PUNTO A**/
void cargar_pedido(Lista *l, Combo c[], int cod_ven, struct tm tiempo, int *cont_id, int *cont_pedidos)
{
    char n_cliente[MAX];
    int id_combo, cant_c, stk, lugar_c, opcion, forma_p, i, a, contador=0;
    float m_total=0, sub_t=0;
    char id_p[60][10] = {"p1", "p2", "p3", "p4", "p5", "p6", "p7", "p8", "p9", "p10", "p11", "p12", "p13", "p14", "p15", "p16", "p17", "p18", "p19", "p20", "p21", "p22", "p23", "p24", "p25", "p26", "p27", "p28", "p29", "p30", "p31", "p32", "p33", "p34", "p35", "p36", "p37", "p38", "p39", "p40", "p41", "p42", "p43", "p44", "p45", "p46", "p47", "p48", "p49", "p50", "p51", "p52", "p53", "p54", "p55", "p56", "p57", "p58", "p59", "p60"};

    Pedido p;
    init_p(&p);

    printf("Registro de Pedido\n*******************\n");


    do
    {
        contador = 0;
        printf("Nombre y Apellido: ");
        scanf("%[^\n]s", n_cliente);
        fflush(stdin);
        for(a=0; a<(strlen(n_cliente)); a++)
        {
           if((n_cliente[a]>=00 && n_cliente[a]<=31) || (n_cliente[a]>=33 && n_cliente[a]<=64) || (n_cliente[a]>=91 && n_cliente[a]<=96) || (n_cliente[a]>=123 && n_cliente[a]<=127) || (n_cliente[a]>=145 && n_cliente[a]<=146)|| (n_cliente[a]>=166 && n_cliente[a]<=180)|| (n_cliente[a]>=184 && n_cliente[a]<=197)|| (n_cliente[a]>=200 && n_cliente[a]<=207)|| (n_cliente[a]>=213 && n_cliente<=223)|| (n_cliente[a]>=238 && n_cliente[a]<=255))
            {
                printf("Valor Incorrecto\n\n");
                contador+=1;
            }
        }
    }
    while(contador!=0);
    set_nombre(&p, n_cliente);
    fflush(stdin);

    set_codigo_vendedor(&p, cod_ven);
    fflush(stdin);

    do
    {
        printf("Combo elegido: ");
        scanf("%d", &id_combo);
        fflush(stdin);
        id_combo -= 1;

        while(id_combo!=0 && id_combo!=1 && id_combo!=2 && id_combo!=3 && id_combo!=4 && id_combo!=5 && id_combo!=6 && id_combo!=7 && id_combo!=8 && id_combo!=9)
        {
            printf("Valor incorrecto\n\n");
            printf("Ingrese nuevamente el Combo elegido: ");
            scanf("%d", &id_combo);
            fflush(stdin);
            id_combo -= 1;
        }

        printf("Cantidad de combos: ");
        scanf("%d", &cant_c);
        fflush(stdin);
        char auxchar;
        auxchar = cant_c;
        while(cant_c > get_stock(c[id_combo]) && (auxchar<48 || auxchar>57))
        {
            printf("No hay suficiente stock! o se ingreso un caracter invalido\nPida menos cantidad\n\n");
            printf("Cantidad de combos: ");
            scanf("%d", &cant_c);
            fflush(stdin);
        }

        stk = get_stock(c[id_combo]) - cant_c;
        set_stock(&c[id_combo], stk);
        set_cant_combos(&p, id_combo, cant_c);

        sub_t = (get_precio_u(c[id_combo]))*cant_c;

        if((get_descuento(c[id_combo]))==1)
        {
            int decision;
            printf("Tiene cupon de descuento?(1.Si 0.No): ");
            scanf("%d", &decision);
            fflush(stdin);
            while(decision!=1 && decision!=0)
            {
                printf("Valor Incorrecto\n\n");
                printf("Tiene cupon de descuento?(1.Si 0.No): ");
                scanf("%d", &decision);
                fflush(stdin);
            }
            if(decision==1)
            {
                sub_t = sub_t - (sub_t/100 * 15);
            }
        }

        set_subtotal(&p, sub_t);

        do
        {
            printf("Quiere otro combos?(1.Si 0.No): ");
            scanf("%d", &opcion);
            fflush(stdin);

            if(opcion!=1 && opcion!=0)
                printf("Valor incorrecto\n\n");
        }
        while(opcion!=1 && opcion!=0);
    }
    while(opcion==1);

    do
    {
        printf("Entrega a domicilio?(1.Si 0.No): ");
        scanf("%d", &lugar_c);
        fflush(stdin);

        if(lugar_c!=0 && lugar_c!=1)
            printf("Valor incorrecto\n\n");
    }
    while(lugar_c!=0 && lugar_c!=1);
    fflush(stdin);

    if(lugar_c==1)
        set_lugar_consumo(&p, lugar_c);

    if(get_lugar_consumo(p)==1)
    {
        m_total = m_total + (get_subtotal(p)+500);
        set_monto_total(&p,m_total);
    }
    else
        set_monto_total(&p, get_subtotal(p));

    do
    {
        printf("Forma de Pago(1.Debito 2.Credito 3.Qr 4.Efectivo): ");
        scanf("%d", &forma_p);
        fflush(stdin);

        if(forma_p!=1 && forma_p!=2 && forma_p!=3 && forma_p!=4)
            printf("Valor incorrecto\n\n");
    }
    while(forma_p!=1 && forma_p!=2 && forma_p!=3 && forma_p!=4);
    set_forma_pago(&p, forma_p);

    set_dia(&p, tiempo.tm_mday);
    set_mes(&p, tiempo.tm_mon+1);
    set_anio(&p, tiempo.tm_year+1900);

    system("cls");
    int counter=0;
    printf("Subtotal: $%.2f\n", get_subtotal(p));

    for(i=0; i<10; i++)
    {
        if(get_lugar_consumo(p)==1)
            counter+=1;
    }

    if(counter!=0)
        printf("Delivery: $500\n");
    else
        printf("Delivery: $0\n");

    printf("--------------------------\n\n");
    printf("Monto Total: $%.2f\n\n\n", get_monto(p));

    int decision = MAX;
    printf("Confirmar pedido?(1.Si 0.No): ");
    scanf("%d", &decision);
    fflush(stdin);

    while(decision!=1 && decision!=0)
    {
        printf("Valor Incorrecto\n\nConfirmar pedido?(1.Si 0.No): ");
        scanf("%d", &decision);
        fflush(stdin);
    }
    if(decision==1)
    {
        set_ID_pedido(&p, id_p[*cont_id]);
        *cont_id+=1;
        insert_lista(l,p);
        *cont_pedidos+=1;
    }
}

/**PUNTO B**/
int busca(Lista *l, char auxID_p[])
{
    reset(l);

    while(isOos(*l)==0)
    {
        if(strcmp(get_ID_pedido(copy_lista(*l)), auxID_p) == 0)
            return 1;

        else
            forwards(l);
    }

    if(isOos(*l)==1)
        return 0;
}

/**PUNTO C**/
void mostrar_datos_pedido_buscado(Lista l, Combo c[])
{
    int i;

    Pedido *aux = (Pedido*)malloc(sizeof(Pedido));
    *aux = copy_lista(l);

    printf("Fecha de compra: %d\\%d\\%d\n", get_dia(copy_lista(l)), get_mes(copy_lista(l)), get_anio(copy_lista(l)));
    printf("ID Pedido: %s\n", get_ID_pedido(*aux));
    printf("Codigo Vendedor: %d\n", get_codigo_vendedor(*aux));

    for(i=0; i<10; i++)
    {
        if(get_cant_combos(*aux, i)!= 0)
        {
            printf("\nCombo %d:\n", i+1);
            printf("Cant.: %d\n", get_cant_combos(copy_lista(l), i));
            printf("Descr.: %s\n\n", get_descripcion(c[i]));
        }

    }

    printf("Cliente: %s\n", get_nombre(*aux));

    switch(get_lugar_consumo(copy_lista(l)))
    {
        case 0: printf("\nLugar de consumo: Local\n"); break;
        case 1: printf("\nLugar de consumo: Delivery\n"); break;
    }
    switch(get_forma_pago(copy_lista(l)))  /** 1.Debito 2.Credito 3.QR 4.Efectivo **/
    {
        case 1: printf("Forma de pago: Debito\n"); break;
        case 2: printf("Forma de pago: Credito\n"); break;
        case 3: printf("Forma de pago: QR\n"); break;
        case 4: printf("Forma de pago: Efectivo\n"); break;
    }

    printf("\nSubtotal: %.2f\n", get_subtotal(copy_lista(l)));
    printf("Monto Total: %.2f\n", get_monto(copy_lista(l)));

    switch(get_entregado(copy_lista(l)))
    {
        case 0: printf("\nEntregado: NO\n\n"); break;
        case 1: printf("\nEntregado: SI\n\n"); break;
    }
    printf("----------------------------------------------\n\n");

    free((void*)aux);
}

/**PUNTO D**/
void muestra_pedidos_mes(Lista l, int mes, Combo c[])
{
    int v=0;

    reset(&l);

    while(isOos(l)==0)
    {
        if(get_mes(copy_lista(l))==mes)
        {
            mostrar_datos_pedido_buscado(l, c);
            v+=1;
            forwards(&l);
        }
        else
            forwards(&l);
    }

    if(v==0)
        printf("No se registraron pedidos en el mes %d\n", mes);
}

/** PUNTO E (AGRUPAR LOS NOMBRES LOS PEDIDOS Y MOSTRARLOS AGRUPADOS)**/
void mostrar_pedidos_nombre(Lista l, Combo c[], int cont_pedidos)
{
    Pedido *aux = (Pedido*)malloc(sizeof(Pedido));
    reset(&l);

    while(!isEmpty(l))
    {
        *aux = copy_lista(l);

        while(!isOos(l))
        {
            if(strcmp(get_nombre(*aux), get_nombre(copy_lista(l)))==0)
            {
                mostrar_datos_pedido_buscado(l, c);
                supress_lista(&l);
            }

            if(!isOos(l))
                forwards(&l);
        }

        printf("<ENTER> Continuar\n\n");
        getchar();
        system("cls");
        reset(&l);
    }

    free((void*)aux);
}

/** PUNTO F **/
void mostrar_pedidos_vendedor(Lista *l, int codigovendedor, Combo c[], int cont_v)  /** EL RESET DEBE SER AFUERA **/
{
    if(isOos(*l) == 1)
    {
        if(cont_v!=0)
            printf("\nLos pedidos del vendedor fueron mostrados exitosamente\n");
        else
            printf("El vendedor %d no registro pedidos\n", codigovendedor);
    }

    else
    {
        if(codigovendedor==get_codigo_vendedor(copy_lista(*l)))
        {
            printf("ID Pedido: %s\n", get_ID_pedido(copy_lista(*l)));
            printf("Monto total: %.2f\n\n", get_monto(copy_lista(*l)));
            cont_v+=1;
            forwards(l);
            mostrar_pedidos_vendedor(l, codigovendedor, c, cont_v); /** LLAMADA DE LA FUNCION RECURSIVA **/
        }
        else
        {
            forwards(l);
            mostrar_pedidos_vendedor(l, codigovendedor, c, cont_v); /** LLAMADA DE LA FUNCION RECURSIVA **/
        }
    }
}

/*** PUNTO G ***/
int contar_pedidos_vendedor(Lista l, int contador, int vendedor)  /** RESET AFUERA **/
{
    if(isOos(l) == 1)
        return contador;

    else
    {
        if(vendedor == get_codigo_vendedor(copy_lista(l)))
        {
            forwards(&l);
            contar_pedidos_vendedor(l, contador+1, vendedor);
        }
        else
        {
            forwards(&l);
            contar_pedidos_vendedor(l, contador, vendedor);
        }
    }
}

/** PUNTO I (Modificar estado de pedido) **/
void modificar_estado_pedido(Lista *l, char auxID_p[], Combo c[])
{
    int z;

    Pedido *aux = (Pedido*)malloc(sizeof(Pedido));

    if(busca(l, auxID_p)==1)
    {
        do
        {
            printf("El pedido ya fue entregado?(1.Si 0.No): ");
            scanf("%d", &z);

            if(z!=1 && z!=0)
                printf("Valor incorrecto");
        }
        while(z!=1 && z!=0);

        *aux = copy_lista(*l);
        set_entregado(aux, z);

        supress_lista(l);
        insert_lista(l, *aux);

        printf("\nEl pedido %s fue modificado correctamente a:\n", auxID_p);
        switch(get_entregado(*aux))
        {
            case 1: printf("Entregado\n"); break;
            case 0: printf("No entregado\n"); break;
        }
    }

    else
        printf("No hay pedido para modificar\n");

    free((void*)aux);
}


/** PUNTO J  Modificar la forma de pago de un pedido según su idpedido  **/
void modificar_formapago(Lista *l, char auxID_p[])
{
    int nueva, cont_v=0;
    Pedido *aux = (Pedido*)malloc(sizeof(Pedido));

    reset(l);

    while(!isOos(*l))
    {
        if(strcmp(auxID_p, get_ID_pedido(copy_lista(*l)) ) == 0 )
        {
            do
            {
                printf("Seleccione la nueva forma de pago(1.Debito 2.Credito 3.QR 4.Efectivo): ");
                scanf("%d", &nueva);

                if(nueva!=1 && nueva!=2 && nueva!=3 && nueva!=4)
                    printf("Valor incorrecto\n\n");
            }
            while(nueva!=1 && nueva!=2 && nueva!=3 && nueva!=4);
            system("cls");

            *aux = copy_lista(*l);
            set_forma_pago(aux, nueva);
            supress_lista(l);
            insert_lista(l, *aux);
            forwards(l);

            cont_v+=1;
        }
        else
            forwards(l);
    }

    if(cont_v==0)
        printf("No hay pedido registrado con ID \"%s\"\n", auxID_p);

    free((void*)aux);
}

/** PUNTO K Modificar nombre de un pedido según su idpedido **/
void modificar_nombre_pedido(Lista *l, char auxID_p[])
{
    Pedido *aux;
    aux = (Pedido*)malloc(sizeof(Pedido));

    char nombre[50];
    int cont_v=0;

    reset(l);

    while(!isOos(*l))
    {
        if(strcmp(auxID_p, get_ID_pedido(copy_lista(*l))) == 0)
        {
            printf("Ingrese el nuevo nombre y apellido: ");
            scanf("%[^\n]s", nombre);

            *aux = copy_lista(*l);
            set_nombre(aux,nombre);
            supress_lista(l);
            insert_lista(l,*aux);
            forwards(l);

            cont_v+=1;
        }
        else
            forwards(l);
    }

    if(cont_v==0)
        printf("No hay pedido registrado con ID \"%s\"\n", auxID_p);

    free((void*)aux);
}

/*** PUNTO L (Anular un pedido por idpedido) ***/
void anular_pedido(Lista *l, char auxID_p[], Combo c[]) /** Crear un archivo copia.txt **/  /** DUDA: ¿Es necesario poner carteles en el archivo copia.txt? **/
{
    int i, cont_v=0;
    FILE *fp;
    fp = fopen("copia.txt", "a");

    reset(l);

    while(!isOos(*l))
    {
        if(strcmp(auxID_p, get_ID_pedido(copy_lista(*l)))==0)
        {
            fprintf(fp, "Fecha de compra: %d\\%d\\%d\n", get_dia(copy_lista(*l)), get_mes(copy_lista(*l)), get_anio(copy_lista(*l)));
            fprintf(fp, "ID Pedido: %s\n", get_ID_pedido(copy_lista(*l)));
            fprintf(fp, "Codigo Vendedor: %d\n\n", get_codigo_vendedor(copy_lista(*l)));
            for(i=0; i<10; i++)
            {
                if(get_cant_combos(copy_lista(*l), i)!= 0)
                    fprintf(fp, "Combo %d:\nCantidad: %d\nDescripcion: %s\n\n", i+1, get_cant_combos(copy_lista(*l), i), get_descripcion(c[i]));
            }
            fprintf(fp, "Cliente: %s\n\n", get_nombre(copy_lista(*l)));
            fprintf(fp, "Lugar de Consumo: %d\n", get_lugar_consumo(copy_lista(*l)));
            fprintf(fp, "Forma de Pago: %d\n\n", get_forma_pago(copy_lista(*l)));
            fprintf(fp, "Subtotal: %.2f\n", get_subtotal(copy_lista(*l)));

            fprintf(fp, "Monto total: %.2f\n\n", get_monto(copy_lista(*l)));
            fprintf(fp, "Entregado?: %d\n", get_entregado(copy_lista(*l)));

            fputs("---------------------------\n", fp);
            fflush(stdin);

            printf("El pedido con ID \"%s\" se copio en un archivo correctamente\n", auxID_p);
            printf("Pedido ID \"%s\" borrado exitosamente\n", auxID_p);
            fflush(stdin);

            supress_lista(l);

            if(isOos(*l)==0)
                forwards(l);

            cont_v+=1;
        }
        else
            forwards(l);
    }

    if(cont_v==0)
        printf("No hay un pedido registrado con ID \"%s\"\n", auxID_p);

    fclose(fp);
}

/** PUNTO LL **/
void formapago_archivo(Lista l, int formapago, Combo c[]) /** CREAR ARCHIVO formaspago.txt **/
{
    int i, contador=0;
    FILE *fp;
    fp = fopen("formaspago.txt", "a");
    reset(&l);

    while(!isOos(l))
    {
        if(formapago==get_forma_pago(copy_lista(l)))
        {
            contador++;
            fprintf(fp, "Fecha de compra: %d\\%d\\%d\n", get_dia(copy_lista(l)), get_mes(copy_lista(l)), get_anio(copy_lista(l)));
            fprintf(fp, "ID Pedido: %s\n", get_ID_pedido(copy_lista(l)));
            fprintf(fp, "Codigo Vendedor: %d\n\n", get_codigo_vendedor(copy_lista(l)));
            for(i=0; i<10; i++)
            {
                if(get_cant_combos(copy_lista(l), i)!= 0)
                    fprintf(fp, "Combo %d:\nCantidad: %d\nDescripcion: %s\n\n", i+1, get_cant_combos(copy_lista(l), i), get_descripcion(c[i]));
            }
            fprintf(fp, "Cliente: %s\n\n", get_nombre(copy_lista(l)));
            fprintf(fp, "Lugar de Consumo: %d\n", get_lugar_consumo(copy_lista(l)));
            fprintf(fp, "Forma de Pago: %d\n\n", get_forma_pago(copy_lista(l)));
            fprintf(fp, "Subtotal: %.2f\n", get_subtotal(copy_lista(l)));

            fprintf(fp, "Monto total: %.2f\n\n", get_monto(copy_lista(l)));
            fprintf(fp, "Entregado?: %d\n", get_entregado(copy_lista(l)));

            fputs("---------------------------\n", fp);
            fflush(stdin);
            forwards(&l);
        }
        else
            forwards(&l);
    }

    printf("Se copiaron %d Archivos con esta forma de pago!!\n", contador);
    fclose(fp);
}

/** PUNTO M **/
void carga_historial(FILE *fp2, Lista *l, int *cont_pedidos)
{
    reset(l);

    Pedido *p = (Pedido*)malloc(sizeof(Pedido));

    int a, auxint;
    float auxfloat;
    char auxchar[MAX];

    rewind(fp2);
    while(feof(fp2)==0)
    {
        init_p(p);

        fscanf(fp2, "%[^\n]s\n", auxchar);
        set_nombre(p, auxchar);
        fflush(stdin);

        fscanf(fp2, "%s\n", auxchar); /** Hay que adaptar el archivo a nuestros id de pedido **/
        set_ID_pedido(p, auxchar);
        fflush(stdin);

        fscanf(fp2, "%d\n", &auxint);
        set_codigo_vendedor(p, auxint);

        for(a=0; a<10; a++)
        {
            fscanf(fp2, "%d\n", &auxint);
            set_cant_combos(p, a, auxint);
        }

        fscanf(fp2, "%d\n", &auxint);
        set_forma_pago(p, auxint);

        fscanf(fp2, "%f\n", &auxfloat);
        set_subtotal(p, auxfloat);

        fscanf(fp2, "%d\n", &auxint);
        set_lugar_consumo(p, auxint);

        fscanf(fp2, "%f\n", &auxfloat);
        set_monto_total(p, auxfloat);

        fscanf(fp2, "%d\n", &auxint);
        set_dia(p, auxint);
        fscanf(fp2, "%d\n", &auxint);
        set_mes(p, auxint);
        fscanf(fp2, "%d\n", &auxint);
        set_anio(p, auxint);

        fscanf(fp2, "%d\n", &auxint);
        set_entregado(p, auxint);

        fscanf(fp2, "%s\n", auxchar);

        insert_lista(l, *p);
        printf("Se registro correctamente el pedido %s\n\n", get_ID_pedido(copy_lista(*l)));
        *cont_pedidos+=1;
        fflush(stdin);
        //forwards(l);

        if(isFull(*l)==1)
        {
            printf("La lista esta llena!");
            break; //duda
        }
    }

    free((void*)p);
}

/**PUNTO N **/
void pedidos_no_entregados(Lista l, Combo c[])
{
    int i;
    reset(&l);

    Pedido *aux = (Pedido*)malloc(sizeof(Pedido));

    while(!isOos(l))
    {
        if(get_entregado(copy_lista(l))==0)
        {
            *aux = copy_lista(l);

            printf("Cliente: %s\n", get_nombre(*aux));
            printf("ID Pedido: %s\n", get_ID_pedido(*aux));
            printf("Codigo Vendedor: %d\n", get_codigo_vendedor(*aux));

            for(i=0; i<10; i++)
            {
                if(get_cant_combos(*aux, i)!= 0)
                printf("Combo: %s\n", get_descripcion(c[i]));
            }

            printf("-------------------------------\n");
        }

        forwards(&l);
    }

    free((void*)aux);
}

/** PUNTO O (Modificar precio y stock del combo según idcombo)**/
void modificar_precioystock(Combo *c, int idcombo)
{

    int i, stock, precio;

    for(i=0; i<10; i++)
    {
        if(idcombo == get_id_combo(c[i]))
        {
            printf("Precio Actual: $%d\n", get_precio_u(c[idcombo]));
            printf("Ingrese el nuevo precio del combo: ");
            scanf("%d", &precio);

            while(precio<0)
            {
                printf("Incorrecto!Ingrese el nuevo precio del combo: ");
                scanf("%d", &precio);
                fflush(stdin);
            }
            set_precio_u(&c[i], precio);

            printf("Nuevo precio: $%d\n\n", get_precio_u(c[idcombo]));
            getchar();
            printf("Stock Actual: %d\n", get_stock(c[idcombo]));
            printf("Ingrese el nuevo stock:  ");
            scanf("%d", &stock);

            while(stock<0)
            {
                printf("Incorrecto!Ingrese el nuevo stock: ");
                scanf("%d", &stock);
            }
            set_stock(&c[i], stock);
            printf("Stock nuevo: %d\n\n", get_stock(c[idcombo]));

            printf("La operacion se realizo correctamente\n\n\n");
        }
    }
}

/** PUNTO P (Mostrar todos los combos)**/
void mostrar_combos(Combo *c)
{
int i;

for(i=0; i<10; i++)
{
printf("********** Combo %d **********\n", i+1);
printf("%s\n", get_descripcion(c[i]));
printf("Precio: $%d\n", get_precio_u(c[i]));
printf("Stock: %d\n", get_stock(c[i]));

if(get_descuento(c[i])==0)
printf("Descuento: NO\n\n");
else
printf("Descuento: SI(15%c con cupon)\n\n", 37);
}
}

/** PUNTO Q (Mostrar precio y stock de un combo por idcombo)**/
void mostrar(Combo *c, int auxID_c)
{
    int i;

    for(i=0; i<10; i++)
    {
        if(auxID_c == get_id_combo(c[i]))
        {
            printf("Combo %d:\n", auxID_c+1);
            printf("--------\n");
            printf("Precio: $%d\n", get_precio_u(c[auxID_c]));
            printf("Stock: %d\n", get_stock(c[auxID_c]));

        }
    }
}

/*** PUNTO R (Mostrar los combos sin stock) ***/
void combos_sin_stock(Combo c[])
{
    int i, contador=0;
    printf("COMBOS SIN STOCK:\n\n");

    for(i=0; i<10; i++)
    {
        if(get_stock(c[i])==0)
        {
            printf("***** Combo %d *****\n", i+1);
            printf("%s\n", get_descripcion(c[i]));
            printf("Precio: $%d\n\n", get_precio_u(c[i]));

            if(get_descuento(c[i])==0)
            printf("Tiene Descuento?: Si\n\n");
            else
            printf("Tiene Descuento?: No\n\n");
            contador++;
            printf("--------------\n\n");
        }
    }

    if(contador==0)
    printf("No hay combos sin stock!\n");
}

/**PUNTO S (VENDEDOR  CON MAYOR VENTAS EN EL MES)**/
void rendimiento_del_vendedor(Lista l, int mes_ventas)
{
    reset(&l);

    int vendedorAux1=1, vendedorAux2=2, vendedorAux3=3;
    int cantVentas1=0, cantVentas2=0, cantVentas3=0;
    while(!isOos(l))
    {
        if(get_mes(copy_lista(l))==mes_ventas)
        {
            if(get_codigo_vendedor(copy_lista(l))==vendedorAux1)
                cantVentas1+=1;

            if(get_codigo_vendedor(copy_lista(l))==vendedorAux2)
                cantVentas2+=1;

            if(get_codigo_vendedor(copy_lista(l))==vendedorAux3)
                cantVentas3+=1;

        }

            forwards(&l);
    }


    if(cantVentas1==0 && cantVentas2==0 && cantVentas3==0)
        printf("No hubo ventas en el mes %d\n\n", mes_ventas);

    if(cantVentas1>cantVentas2 && cantVentas1>cantVentas3)
        printf("El vendedor 1 tuvo mayor ventas en este mes\n");

    if(cantVentas2>cantVentas1 && cantVentas2>cantVentas3)
        printf("El vendedor 2 tuvo mayor ventas en este mes\n");

    if(cantVentas3>cantVentas2 && cantVentas3>cantVentas1)
        printf("El vendedor 3 tuvo mayor ventas en este mes\n");




    if((cantVentas1 == cantVentas2) && cantVentas1>cantVentas3)
        printf("Los vendedores 1 y 2 tuvieron mayor ventas en este mes\n");

    if((cantVentas1 == cantVentas3) && cantVentas1>cantVentas2)
        printf("Los vendedores 1 y 3 tuvieron mayor ventas en este mes\n");

    if((cantVentas2 == cantVentas3) && cantVentas2>cantVentas1)
        printf("Los vendedores 2 y 3 tuvieron mayor ventas en este mes\n");



    if((cantVentas1 == cantVentas2) && (cantVentas1 == cantVentas3) && cantVentas1!=0)
        printf("Los vendedores 1, 2 y 3 tuvieron mayor ventas en este mes\n");

}

/** PUNTO T (Cambiar el Vendedor) **/
void cambiar_vendedor(int *codigo_vendedor)
{
    int codigo = MAX;

    printf("Ingrese el codigo de vendedor nuevo(Codigos Validos: 1, 2, 3): ");
    scanf("%d", &codigo);
    fflush(stdin);

    while(codigo!=1 && codigo !=2 && codigo !=3)
    {
        printf("Invalido!! Ingrese el codigo de vendedor nuevo(Codigos Validos: 1, 2, 3): ");
        scanf("%d", &codigo);
        fflush(stdin);
    }
*codigo_vendedor = codigo;
}

int main()
{
    Combo c[10];
    Pedido p;
    Lista l;

    int count = 0, cant, cont_id=0, cont_pedidos=0;
    char id_p[60][10] = {"p1", "p2", "p3", "p4", "p5", "p6", "p7", "p8", "p9", "p10", "p11", "p12", "p13", "p14", "p15", "p16", "p17", "p18", "p19", "p20", "p21", "p22", "p23", "p24", "p25", "p26", "p27", "p28", "p29", "p30", "p31", "p32", "p33", "p34", "p35", "p36", "p37", "p38", "p39", "p40", "p41", "p42", "p43", "p44", "p45", "p46", "p47", "p48", "p49", "p50", "p51", "p52", "p53", "p54", "p55", "p56", "p57", "p58", "p59", "p60"};
    int cod_ven, opcion;

    FILE *fp1, *fp2;
    fp1 = fopen("menu.txt", "r");
    fp2 = fopen("carga_pedido.txt", "r");

    printf("PROGRAMA DE REGISTRO DE VENTAS\n\n\n");
    do
    {
        printf("Ingrese su codigo de vendedor(Validos: 1, 2 y 3): ");
        scanf("%d", &cod_ven);
        fflush(stdin);
        if(cod_ven!=1 && cod_ven!=2 && cod_ven!=3)
            printf("Valor Incorrecto!\n\n");
    }
    while(cod_ven!=1 && cod_ven!=2 && cod_ven!=3);

    printf("\n\n\n<ENTER> Inicio");
    getchar();
    system("cls");

    time_t now = time(NULL);
    struct tm *tiempo = localtime(&now);



    inits(&p, c, &l, fp1);

    do
    {
        printf("\t\tREGISTRO DE VENTAS\n**************************************************\n");
        printf("\t<1> Cargar pedido\n");  //Punto a
        printf("\t<2> Mostrar datos del pedido por ID\n"); //Punto c
        printf("\t<3> Mostrar pedidos del mes\n");  //Punto d
        printf("\t<4> Mostrar pedidos por nombre\n");  //Punto e
        printf("\t<5> Mostrar pedidos del vendedor\n");  //Punto f
        printf("\t<6> Contar pedidos por vendedor\n");  //Punto g
        printf("\t<7> Modificar estado del pedido\n");  //Punto i
        printf("\t<8> Modificar forma de pago\n");  //Punto j
        printf("\t<9> Modificar nombre del pedido\n");  //Punto k
        printf("\t<10> Anular pedido\n"); //Punto l
        printf("\t<11> Almacenar los pedidos pagados\n");  //Punto ll
        printf("\t<12> Precarga de pedidos anteriores\n");  //Punto m
        printf("\t<13> Mostrar pedidos no entregados\n");  //Punto n
        printf("\t<14> Modificar precio y stock del combo\n");  //Punto o
        printf("\t<15> Mostrar todos los combos\n");  //Punto p
        printf("\t<16> Mostrar precio y stock del combo\n");  //Punto q
        printf("\t<17> Mostrar combos sin stock\n");  //Punto r
        printf("\t<18> Informar mejor vendedor\n");  //Punto s
        printf("\t<19> Cambiar vendedor\n");  //Punto t
        printf("\t<20> Mostrar lista completa\n");
        printf("\t<0> Salir\n");
        printf("**************************************************\n");

        opcion = MAX;
        printf("Opcion: ");
        scanf("%d", &opcion);
        fflush(stdin);

        if(opcion!=20 && opcion!=0 && opcion!=1 && opcion!=2 && opcion!=3 && opcion!=4 && opcion!=5 && opcion!=6 && opcion!=7 && opcion!=8 && opcion!=9 && opcion!=10 && opcion!=11 && opcion!=12 && opcion!=13 && opcion!=14 && opcion!=15 && opcion!=16 && opcion!=17 && opcion!=18 && opcion!=19)
        {
            printf("Valor Incorrecto!\n\n\n");
            printf("<ENTER> Reintentar");
            getchar();
            system("cls");
        }

        system("cls");

        switch(opcion)
        {
            case 1:
            {
                cargar_pedido(&l, c, cod_ven, *tiempo, &cont_id, &cont_pedidos);

                printf("\n\n\n<ENTER> Finalizar");
                getchar();
                system("cls");

                //mostrar_lista(l);
            };break;

            case 2:
            {
                int i, v=0;
                char auxID_p[10];

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el ID del pedido a buscar: ");
                        scanf("%s", auxID_p);
                        fflush(stdin);

                        for(i=0; i<60; i++)
                        {
                            if(strcmp(auxID_p, id_p[i])==0)
                                v+=1;
                        }
                        if(v==0)
                            printf("Valor incorrecto\n\n");
                    }
                    while(v==0);
                    system("cls");

                    busca(&l, auxID_p);

                    if(isOos(l)==1)
                        printf("El pedido de ID %s no se encuentra registrado.\n", auxID_p);
                    else
                        mostrar_datos_pedido_buscado(l, c);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            };break;

            case 3:
            {
                int mes;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el mes a buscar: ");
                        scanf("%d", &mes);
                        fflush(stdin);

                        if(mes!=1 && mes!=2 && mes!=3 && mes!=4 && mes!=5 && mes!=6 && mes!=7 && mes!=8 && mes!=9 && mes!=10 && mes!=11 && mes!=12)
                            printf("valor incorrecto\n\n");
                    }
                    while(mes!=1 && mes!=2 && mes!=3 && mes!=4 && mes!=5 && mes!=6 && mes!=7 && mes!=8 && mes!=9 && mes!=10 && mes!=11 && mes!=12);
                    system("cls");

                    muestra_pedidos_mes(l, mes, c);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");


                }
            };break;

            case 4:
            {
                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    mostrar_pedidos_nombre(l, c, cont_pedidos);


                }
            };break;

            case 5:
            {
                int codigovendedor, cont_v=0;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    reset(&l);

                    do
                    {
                        printf("Ingrese el codigo del vendedor a buscar: ");
                        scanf("%d", &codigovendedor);
                        fflush(stdin);

                        if(codigovendedor!=1 && codigovendedor!=2 &&codigovendedor!=3)
                            printf("Valor incorrecto\n\n");
                    }
                    while(codigovendedor!=1 && codigovendedor!=2 &&codigovendedor!=3);
                    system("cls");

                    mostrar_pedidos_vendedor(&l, codigovendedor, c, cont_v);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            };break;

            case 6:
            {
                int vendedor = 0, contador = 0;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    reset(&l);

                    do
                    {
                        printf("Ingrese el codigo del vendedor a buscar: ");
                        scanf("%d", &vendedor);
                        fflush(stdin);

                        if(vendedor!=1 && vendedor!=2 && vendedor!=3)
                            printf("Valor incorrecto\n\n");
                    }
                    while(vendedor!=1 && vendedor!=2 && vendedor!=3);
                    system("cls");

                    printf("Cantidad de pedidos registrados por el vendedor %d: %d\n", vendedor, contar_pedidos_vendedor(l, contador, vendedor));
                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            };break;

            case 7:
            {
                char auxID_p[10];
                int v=0, i;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el ID del pedido a buscar: ");
                        scanf("%s", auxID_p);
                        fflush(stdin);

                        for(i=0; i<60; i++)
                        {
                            if(strcmp(auxID_p, id_p[i])==0)
                                v+=1;
                        }
                        if(v==0)
                            printf("Valor incorrecto\n\n");
                    }
                    while(v==0);
                    system("cls");

                    modificar_estado_pedido(&l, auxID_p, c);
                    getchar();

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            };break;

            case 8:
            {
                char auxID_p[10];
                int v=0, i;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el ID del pedido a buscar: ");
                        scanf("%s", auxID_p);
                        fflush(stdin);

                        for(i=0; i<60; i++)
                        {
                            if(strcmp(auxID_p, id_p[i])==0)
                                v+=1;
                        }
                        if(v==0)
                            printf("Valor incorrecto\n\n");
                    }
                    while(v==0);
                    system("cls");

                    modificar_formapago(&l, auxID_p);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            };break;

            case 9:
            {
                char auxID_p[10];
                int v=0, i;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el ID del pedido a buscar: ");
                        scanf("%s", auxID_p);
                        fflush(stdin);

                        for(i=0; i<60; i++)
                        {
                            if(strcmp(auxID_p, id_p[i])==0)
                                v+=1;
                        }
                        if(v==0)
                            printf("Valor incorrecto\n\n");
                    }
                    while(v==0);
                    system("cls");

                    modificar_nombre_pedido(&l, auxID_p);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            }; break;

            case 10:
            {
                char auxID_p[10];
                int v=0, i;

                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el ID del pedido a buscar: ");
                        scanf("%s", auxID_p);
                        fflush(stdin);

                        for(i=0; i<60; i++)
                        {
                            if(strcmp(auxID_p, id_p[i])==0)
                                v+=1;
                        }
                        if(v==0)
                            printf("Valor incorrecto\n\n");
                    }
                    while(v==0);
                    system("cls");

                    anular_pedido(&l, auxID_p, c);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            }; break;

            case 11:
            {


                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    int formapago;

                    do
                    {
                        printf("Ingrese la forma de pago a buscar(1.Debito 2.Credito 3.QR 4.Efectivo): ");
                        scanf("%d", &formapago);
                        fflush(stdin);

                        if(formapago!=1 && formapago!=2 && formapago!=3 && formapago!=4)
                            printf("Valor incorrecto\n\n");
                    }
                    while(formapago!=1 && formapago!=2 && formapago!=3 && formapago!=4);
                    system("cls");

                    formapago_archivo(l, formapago, c);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            }; break;

            case 12:
            {

                if(isFull(l)==1 || count!=0)
                {printf("La lista esta llena o la precarga ya fue realizada\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    carga_historial(fp2, &l, &cont_pedidos);
                    count +=1;
                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            }; break;

            case 13:
            {


                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
            }

            else
            {
            pedidos_no_entregados(l,c);

            printf("\n\n<ENTER> Finalizar");
            getchar();
            system("cls");
            }
            }; break;

            case 14:
            {

                int id_auxiliar = MAX;

                do
                {
                    printf("De cual combo desea cambiar su precio y stock?(Ingrese su id): ");
                    scanf("%d", &id_auxiliar);
                    fflush(stdin);
                    id_auxiliar -=1;

                    if(id_auxiliar!=0 && id_auxiliar!=1 && id_auxiliar!=2 && id_auxiliar!=3 && id_auxiliar!=4 && id_auxiliar!=5 && id_auxiliar!=6 && id_auxiliar!=7 && id_auxiliar!=8 && id_auxiliar!=9)
                        printf("Valor incorrecto\n\n");
                }
                while(id_auxiliar!=0 && id_auxiliar!=1 && id_auxiliar!=2 && id_auxiliar!=3 && id_auxiliar!=4 && id_auxiliar!=5 && id_auxiliar!=6 && id_auxiliar!=7 && id_auxiliar!=8 && id_auxiliar!=9);
                system("cls");

                modificar_precioystock(c, id_auxiliar);
                getchar();

                printf("\n\n<ENTER> Finalizar");
                getchar();
                system("cls");
            }; break;

            case 15:
            {
                mostrar_combos(c);

                printf("\n\n<ENTER> Finalizar");
                getchar();
                system("cls");
            }; break;

            case 16:
            {
                int auxID_combo = MAX;

                do
                {
                    printf("Ingrese ID del combo a buscar: ");
                    scanf("%d", &auxID_combo);
                    fflush(stdin);
                    auxID_combo-=1;

                    if(auxID_combo!=0 && auxID_combo!=1 && auxID_combo!=2 && auxID_combo!=3 && auxID_combo!=4 && auxID_combo!=5 && auxID_combo!=6 && auxID_combo!=7 && auxID_combo!=8 && auxID_combo!=9)
                        printf("Valor incorrecto\n\n");

                }
                while(auxID_combo!=0 && auxID_combo!=1 && auxID_combo!=2 && auxID_combo!=3 && auxID_combo!=4 && auxID_combo!=5 && auxID_combo!=6 && auxID_combo!=7 && auxID_combo!=8 && auxID_combo!=9);
                system("cls");

                mostrar(c, auxID_combo);

                printf("\n\n<ENTER> Finalizar");
                getchar();
                system("cls");
            }; break;

            case 17:
            {
                combos_sin_stock(c);

                printf("\n\n<ENTER> Finalizar");
                getchar();
                system("cls");

            }; break;

            case 18:
            {
                int mes = MAX;



                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }

                else
                {
                    do
                    {
                        printf("Ingrese el mes a buscar: ");
                        scanf("%d", &mes);
                        fflush(stdin);

                        if(mes!=1 && mes!=2 && mes!=3 && mes!=4 && mes!=5 && mes!=6 && mes!=7 && mes!=8 && mes!=9 && mes!=10 && mes!=11 && mes!=12)
                            printf("valor incorrecto\n\n");
                    }
                    while(mes!=1 && mes!=2 && mes!=3 && mes!=4 && mes!=5 && mes!=6 && mes!=7 && mes!=8 && mes!=9 && mes!=10 && mes!=11 && mes!=12);
                    system("cls");

                    rendimiento_del_vendedor(l, mes);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
                }
            }break;

            case 19:
            {
                cambiar_vendedor(&cod_ven);

                printf("\n\n<ENTER> Finalizar");
                getchar();
                system("cls");
            }break;

            case 20:
            {
                if(cont_pedidos==0)
                {
                    printf("No se cargaron pedidos.\n\n");

                    printf("\n\n<ENTER> Volver");
                    getchar();
                    system("cls");
                }
                else
                    mostrar_lista(l);

                    printf("\n\n<ENTER> Finalizar");
                    getchar();
                    system("cls");
            };break;

            case 0:
            {
                printf("PROGRAMA FINALIZADO!\n\n");

                printf("\n\n<ENTER> Finalizar");
                getchar();
                system("cls");
            }
        }
    }
    while(opcion!=0);

    fclose(fp1);
return 0;}
