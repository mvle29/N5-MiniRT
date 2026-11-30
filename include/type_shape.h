/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_shape.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 15:35:21 by marvin            #+#    #+#             */
/*   Updated: 2026/10/10 15:35:21 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPE_SHAPE_H
#define TYPE_SHAPE_H

typedef struct s_sphere
{
	double	diameter;
}	t_sphere;

typedef struct	s_triangle
{
	double	a;
	double	b;
	double	c;
}	t_triangle;

typedef struct s_plane
{
	t_vec3	normal;
}	t_plane;

typedef struct s_cylinder
{
	t_vec3	leader_vec; // droite directrice
	double	diameter;
	double	height;
}	t_cylinder;

enum e_type // enum a surpprimer si non utilisee dans parsing
{
	SPHERE,
	PLANE,
	CYLINDER,
	TRIANGLE,
};

typedef union
{
	t_sphere	sphere;
	t_cylinder	cylinder;
	t_plane		plane;
	t_triangle	triangle;
}	u_shape;

typedef struct s_shape t_shape;

typedef struct s_shape
{
	enum e_type		type;
	u_shape			data;
	int				(*is_in_shape) (t_ray3 *ray, t_shape *shape, t_vec3 shape_origin, double *soluces);
	t_vec3			(*get_surface_normal) (t_vec3 point, t_shape *shape, t_vec3 shape_origin);
}	t_shape;

#endif




/*


vt = fonctions
params = offset etc....

enum :
-kind
	OBJ
	CAM
	LIGHT
	KIND_COUNT

nos types de fonction dependent du kind et parfois sous kind.
On a une enum aussi qui correspond a la demande :
	ASK_ROTATE
	ASK_MOVE
	ASK_CHANGE_COLOR
	ASK_RESIZE
	ASK_COUNT

on a un tableau de vt pour chaque kind ? : vt_kind[nb_of_kinds].

/!\ Meilleur qu une assignation de ptr de fn ? Puisque on peut pas faire ca au moment du
parsing (selection varie).

vt_kind
{
	TRY_REQUEST()
	UPD_DATA()
}

try_request_obj par ex renverra a try_request + specifique.(ex sphere)
-> Pour faire ca : utilisation de l enum dans shape.

IF (vt_kind[KIND].TRY_REQUEST)
	vt_kind[KIND].UPD_DATA()

REGROUPER TTES LES ENUMS DE TYPES.
vt_kind[KIND] redistribue comme ca ensuite a vt_kind[SOUS_KIND] !

Il nous faut : les params hardcodes de chaque type pour savoir ce qu on peut faire ?
ouun tableau de fn pour chaque truc ? -> oui pour ca en vrai ?

Comment savoir ce qui est pro a faire ?

Peut etre faire les Params hard codes plus tard
(offset step etc?).


TABLE DE HACHE AVEC TTES LES SPECIFICITES ?
consult(ASK, KIND) ?

Mais ca signifie que on a un result de hach pour chaque ASK + KIND de dispo.
(en vrai oui?)

(ou avoir un field descriptor de nos asset ? Mais il faudrait generaliser ca a l init ? flemme)

Recherche (dans ma tete) : l utilite de field descriptor, la relation avec l OOP,
est ce que ca denature le C

donc a partir de kind (OBJ, LIGHT, CAM) on fait : vt

vt_tables
{
	obj
	light
	cam
}



Donc en terme d archi :

on a s_shape
	union pour le trype de u_shape avec data appropriée
et fn is_in shape et get_surface pr tous.


donc on pourrait avoir :
	tjrs void * : l addresse existe deja.
	vt_table pour chaque type (object light et cam)
		sous vt_table pour chauqe sous type ? (cylinder etc)


*/
