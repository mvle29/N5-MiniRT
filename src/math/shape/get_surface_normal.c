/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_surface_normal.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 02:33:16 by marvin            #+#    #+#             */
/*   Updated: 2026/10/14 02:33:16 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_math.h"
#include "cste_miniRT.h"

// A corriger : get_..._normal ne doit pas recevoir t_shape *shape mais u_shape direct (bc d info inutiles)
// aussi transmettre peut etre uniquement des pointeurs pour o_ptimisation.
// idem pour is_in_shape.

t_vec3	get_sphere_normal(t_vec3 point, t_shape *shape, t_vec3 shape_origin)
{
	(void)shape;
	return (normalize(sub_vec(point, shape_origin)));
}

t_vec3	get_plane_normal(t_vec3 point, t_shape *shape, t_vec3 shape_origin)
{
	(void)point;
	(void)shape_origin;
	return (shape->data.plane.normal);
}

t_vec3	get_cylinder_normal(t_vec3 point, t_shape *shape, t_vec3 shape_origin)
{
	t_vec3	o_p;
	t_vec3	o_pprime;
	t_vec3	pprime_p;
	double	o_pprime_height;

	o_p = sub_vec(point, shape_origin);
	o_pprime_height = dot(o_p, shape->data.cylinder.leader_vec);
	if (o_pprime_height + EPSILON >= shape->data.cylinder.height / 2.0)
		return (shape->data.cylinder.leader_vec);
	if (-o_pprime_height + EPSILON >= shape->data.cylinder.height / 2.0)
		return (mult_by_k_vec(shape->data.cylinder.leader_vec, -1));
	o_pprime = mult_by_k_vec(shape->data.cylinder.leader_vec, o_pprime_height);
	pprime_p = sub_vec(o_p, o_pprime);
	return (normalize(pprime_p));
}
/*
o_p = vec qui va de shape origin à point
o_pprime correspond au vecteur qui part de shape origin et arrive sur le point p reporte sur la droite directrice du cylindre.
->composantes leader vec presentes dans o_p
*/
