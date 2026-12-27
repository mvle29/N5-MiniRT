/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_vec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grivault <grivault@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 20:46:14 by grivault          #+#    #+#             */
/*   Updated: 2026/12/25 20:46:28 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_vector.h"
#include <math.h>

t_vec3	rotate_vec(t_vec3 v, t_vec3 axis, double angle)
{
	t_vec3	k;
	t_vec3	t1;
	t_vec3	t2;
	t_vec3	t3;

	k = normalize(axis);
	t1 = mult_by_k_vec(v, cos(angle));
	t2 = mult_by_k_vec(vec_product(k, v, 0), sin(angle));
	t3 = mult_by_k_vec(k, dot(k, v) * (1.0 - cos(angle)));
	return (add_vec(add_vec(t1, t2), t3));
}

