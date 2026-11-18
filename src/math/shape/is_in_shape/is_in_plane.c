/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_in_plane.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 18:14:33 by marvin            #+#    #+#             */
/*   Updated: 2026/11/18 18:14:33 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_math.h"
#include "cste_miniRT.h"

int	is_in_plane(t_ray3 *ray, t_shape *plane, t_vec3 plane_origin, double *soluces)
{
	double	denom;
	t_vec3	o_r;

	denom = dot(ray->vec, plane->data.plane.normal);
	o_r = sub_vec(plane_origin, ray->origin);
	if (fabs(denom) < EPSILON)
	{
		if (fabs(dot(o_r, ray->vec)) <= 1.0 + EPSILON
		&& fabs(dot(o_r, ray->vec)) >= 1.0 - EPSILON)
		{
			soluces[0] = DBL_MIN;
			soluces[1] = DBL_MAX;
			return (3);
		}
		return (0);
	}
	soluces[0] = dot(o_r, plane->data.plane.normal) / denom;
	if (soluces[0] < 0.0)
		return (0);
	return (1);
}
