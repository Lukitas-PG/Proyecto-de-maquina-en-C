#ifndef PEDIDO_H_INCLUDED
#define PEDIDO_H_INCLUDED

typedef struct{
int dia;
int mes;
int anio;
}Fecha;

typedef struct{
char NombyAp[MAX];
char ID_pedido[10];
int codigo_vendedor;
int cant_combos[10];/**Cada posicion es un combo, que almacena en dicha posicion la cantidad pedida de dicho combo**/
int forma_pago; /** 1.Debito 2.Credito 3.QR 4.Efectivo **/
float subtotal; /**suma de los combos pedidos incluyendo descuentos**/
int lugar_consumo; /** 0. Consume en el local   1. Delivery(+$500)**/
float monto_total;  /**Total a pagar con o sin delivery **/
Fecha fecha_compra;  //Preguntar sobre mayor o igual a la actual
int entregado; /** 1.Si 0.No (NO por defecto)**/
}Pedido;

void init_p(Pedido *p)
{
int i;
//strcpy(p->NombyAp," ");
p->lugar_consumo = 0;
p->forma_pago = 0;
p->entregado = 0;
p->subtotal = 0;

for(i=0; i<10; i++){
p->cant_combos[i] = 0;
}
}

void set_nombre(Pedido *p, char n_cliente[])     /** NombyAp **/
{
strcpy(p->NombyAp, n_cliente);
}

char* get_nombre(Pedido p)
{
char *aux;
aux = (char*)malloc(sizeof(char)*MAX);
strcpy(aux, p.NombyAp);

return aux;
}

void set_ID_pedido(Pedido *p, char id_p[])        /** ID_pedido **/
{
    strcpy(p->ID_pedido, id_p);
}

char* get_ID_pedido(Pedido p)
{
char *aux;
aux = (char*)malloc(sizeof(char)*10);
strcpy(aux, p.ID_pedido);

return aux;
}

void set_codigo_vendedor(Pedido *p, int cod_ven)             /** codigo_vendedor **/
{
p->codigo_vendedor=cod_ven;
}

int get_codigo_vendedor(Pedido p)
{
return p.codigo_vendedor;
}

void set_cant_combos(Pedido *p, int id_combo, int cant_c)              /** cant_combos **/
{
p->cant_combos[id_combo] += cant_c;
}

int get_cant_combos(Pedido p, int id_combo)
{
return p.cant_combos[id_combo];
}

void set_forma_pago(Pedido *p, int forma_p)                   /** forma_pago **/
{
p->forma_pago = forma_p;
}

int get_forma_pago(Pedido p)
{
return p.forma_pago;
}

void set_subtotal(Pedido *p, float sub_t)                     /** subtotal **/
{
p->subtotal += sub_t;
}

float get_subtotal(Pedido p)
{
return p.subtotal;
}

void set_lugar_consumo(Pedido *p, int lugar_c)                 /** lugar_consumo **/
{
p->lugar_consumo = lugar_c;
}

int get_lugar_consumo(Pedido p)
{
return p.lugar_consumo;
}

void set_monto_total(Pedido *p, float m_total)             /** monto_total **/
{
p->monto_total = m_total;
}

float get_monto(Pedido p)
{
return p.monto_total;
}

void set_dia(Pedido *p, int dia)                       /** fecha_compra **/  /** dia **/
{
p->fecha_compra.dia = dia;
}

int get_dia(Pedido p)
{
return p.fecha_compra.dia;
}

void set_mes(Pedido *p, int mes)                     /** mes **/
{
p->fecha_compra.mes = mes;
}

int get_mes(Pedido p)
{
return p.fecha_compra.mes;
}

void set_anio(Pedido *p, int anio)                    /** anio **/
{
p->fecha_compra.anio = anio;
}

int get_anio(Pedido p)
{
return p.fecha_compra.anio;
}

Fecha get_fecha(Pedido p)
{
return p.fecha_compra;
}

void set_entregado(Pedido *p, int entreg)                /** entregado **/
{
p->entregado = entreg;
}

int get_entregado(Pedido p)
{
return p.entregado;
}

#endif // PEDIDO_H_INCLUDED
