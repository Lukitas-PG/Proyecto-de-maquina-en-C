#ifndef COMBO_H_INCLUDED
#define COMBO_H_INCLUDED

typedef struct{
int id_combo;             /**entero corresponde a la posición del arreglo**/
char descripcion[MAX];
int stock;
int precio_u;           /**Monto en pesos**/
int descuento;            /**0 - Ninguno,  1 - Descuento 15% con cupon(si o si)**/
}Combo;

void init_c(Combo *c)
{
(*c).id_combo=0;
(*c).precio_u=0;
(*c).descuento=0;


}

void set_id_combo(Combo *c, int combo_id)
{
c->id_combo = combo_id;
}

int get_id_combo(Combo c)
{
return c.id_combo;
}

void set_descripcion(Combo *c, char descrip[])
{
strcpy(c->descripcion, descrip);
}

char* get_descripcion(Combo c)
{
char *aux;
aux=(char*)malloc(sizeof(char)*MAX);
strcpy(aux, c.descripcion);

return aux;
}

void set_stock(Combo *c, int stk)
{
c->stock = stk;
}

int get_stock(Combo c)
{
return c.stock;
}

void set_precio_u(Combo *c, int precio)
{
c->precio_u = precio;
}

int get_precio_u(Combo c)
{
return c.precio_u;
}

void set_descuento(Combo *c, int desc)
{
c->descuento = desc;
}

int get_descuento(Combo c)
{
return c.descuento;
}

#endif // COMBO_H_INCLUDED
