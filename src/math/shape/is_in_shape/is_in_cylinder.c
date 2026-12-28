/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_in_cylinder.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 21:04:47 by marvin            #+#    #+#             */
/*   Updated: 2026/11/14 21:04:47 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_math.h"
#include "cste_miniRT.h"


int	cylinder_get_side_solutions(struct s_cy_utils *cy, double radius, double *soluces)
{
	t_vec3	eq;
	int		nb_soluces_wout_height;


	eq.x = dot(cy->r_horizontal_to_cy, cy->r_horizontal_to_cy);
	eq.y = 2.0 * dot(cy->rprime_r, cy->r_horizontal_to_cy);
	eq.z = dot(cy->rprime_r, cy->rprime_r) - radius * radius;
	if (fabs(eq.x) < EPSILON)
	{
		if (fabs(eq.z) < EPSILON)
		{
			nb_soluces_wout_height = 3;
			soluces[0] = DBL_MIN;
			soluces[1] = DBL_MAX;
		}
		else
			nb_soluces_wout_height = 0;
	}
	else
		nb_soluces_wout_height = get_2nd_degree_soluce(eq.x, eq.y, eq.z, soluces);
	return (nb_soluces_wout_height);
}

static int	is_in_height(double soluce, struct s_cy_utils *cy, double height)
{
	double	height_soluce;

	height_soluce = cy->rprime_height + cy->r_parallel_to_cy_coeff * soluce;
	if (height_soluce < -height / 2.0 || height_soluce > height / 2.0)
		return (0);
	return (1);
}

int	cylinder_limit_height(struct s_cy_utils *cy, t_cylinder *cylinder, int nb_soluces, double *soluces)
{
	int		i;
	double	top;
	double	bottom;

	i = 0;
	if (nb_soluces == 3)
	{
		top = (cylinder->height / 2.0 - cy->rprime_height) / cy->r_parallel_to_cy_coeff;
		bottom = (-cylinder->height / 2.0 - cy->rprime_height) / cy->r_parallel_to_cy_coeff;
		soluces[0] = min(top, bottom);
		soluces[1] = max(top, bottom);
		return (3);
	}
	else
	{
		while (i < nb_soluces)
		{
			if (!is_in_height(soluces[i], cy, cylinder->height))
			{
				if (nb_soluces == 2 && i == 0)
					soluces[0] = soluces[1];
				nb_soluces--;
				i--;
			}
			i++;
		}
	}
	return (nb_soluces);
}

/*static int	is_in_cap()
{

}*/

static int  hit_cap(struct s_cy_utils *cy, double radius, double cap_h, double *t)
{
	t_vec3  radial;

	*t = (cap_h - cy->rprime_height) / cy->r_parallel_to_cy_coeff;
	radial = add_vec(cy->rprime_r, mult_by_k_vec(cy->r_horizontal_to_cy, *t));
	return (dot(radial, radial) <= radius * radius);
}

int cylinder_get_cap_solutions(struct s_cy_utils *cy, t_cylinder *data,
		int nb_soluces, double *soluces)
{
	double  radius;
	double  half_h;

	if (fabs(cy->r_parallel_to_cy_coeff) < EPSILON)
		return (nb_soluces);
	radius = data->diameter / 2.0;
	half_h = data->height / 2.0;
	if (nb_soluces < 2)
		nb_soluces += hit_cap(cy, radius, half_h, &soluces[nb_soluces]);
	if (nb_soluces < 2)
		nb_soluces += hit_cap(cy, radius, -half_h, &soluces[nb_soluces]);
	return (nb_soluces);
}

int	is_in_cylinder(t_ray3 *ray, t_shape *cylinder, t_vec3 shape_origin, double *soluces)
{
	struct s_cy_utils	cy;
	int					nb_soluces;
	t_vec3				o_r;
	t_vec3				o_rprime;

	o_r = sub_vec(ray->origin, shape_origin);
	cy.rprime_height = dot(cylinder->data.cylinder.leader_vec, o_r);
	o_rprime = mult_by_k_vec(cylinder->data.cylinder.leader_vec, cy.rprime_height);
	cy.rprime_r = sub_vec(o_r, o_rprime);
	cy.r_parallel_to_cy_coeff = dot(ray->vec, cylinder->data.cylinder.leader_vec);
	cy.r_horizontal_to_cy = sub_vec(ray->vec, (mult_by_k_vec(cylinder->data.cylinder.leader_vec, cy.r_parallel_to_cy_coeff)));

	nb_soluces = cylinder_get_side_solutions(&cy, cylinder->data.cylinder.diameter / 2.0, soluces);
	nb_soluces = cylinder_limit_height(&cy, &(cylinder->data.cylinder), nb_soluces, soluces);
	nb_soluces = cylinder_get_cap_solutions(&cy, &(cylinder->data.cylinder), nb_soluces, soluces);
	return (nb_soluces);
}
