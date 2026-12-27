/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_transforms.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grivault <grivault@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 20:39:52 by grivault          #+#    #+#             */
/*   Updated: 2026/12/25 20:40:05 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fn_mlx.h"
#include "fn_math.h"

int	translate_selected(t_engine *eng, int key)
{
	t_vec3	*pos;
	t_vec3	d;

	pos = &eng->scene.cam.origin;
	if (eng->sel_obj)
		pos = &((t_object *)eng->sel_obj->content)->origin;
	else if (eng->sel_light)
		pos = &((t_light *)eng->sel_light->content)->origin;
	if (key == XK_w || key == XK_z)
		d = mult_by_k_vec(eng->scene.cam.fwd, MOVE_STEP);
	else if (key == XK_s)
		d = mult_by_k_vec(eng->scene.cam.fwd, -MOVE_STEP);
	else if (key == XK_d)
		d = mult_by_k_vec(eng->scene.cam.right, MOVE_STEP);
	else if (key == XK_a || key == XK_q)
		d = mult_by_k_vec(eng->scene.cam.right, -MOVE_STEP);
	else if (key == XK_space)
		d = mult_by_k_vec(eng->scene.cam.up, MOVE_STEP);
	else if (key == XK_Shift_L || key == XK_Shift_R)
		d = mult_by_k_vec(eng->scene.cam.up, -MOVE_STEP);
	else
		return (0);
	*pos = add_vec(*pos, d);
	return (1);
}

static int	rot_by_key(t_vec3 *v, t_vec3 up, t_vec3 right, int key)
{
	if (key == XK_Right)
		*v = normalize(rotate_vec(*v, up, ROT_ANGLE));
	else if (key == XK_Left)
		*v = normalize(rotate_vec(*v, up, -ROT_ANGLE));
	else if (key == XK_Up)
		*v = normalize(rotate_vec(*v, right, -ROT_ANGLE));
	else if (key == XK_Down)
		*v = normalize(rotate_vec(*v, right, ROT_ANGLE));
	else
		return (0);
	return (1);
}

static int	rotate_cam(t_cam *cam, int key)
{
	t_vec3	fwd;
	t_vec3	world_up;

	fwd = cam->fwd;
	world_up = build_vec3(0.0, 1.0, 0.0);
	if (!rot_by_key(&fwd, world_up, cam->right, key))
		return (0);
	if (fabs(fwd.y) > 0.99 && fabs(fwd.y) > fabs(cam->fwd.y))
		return (0);
	cam->fwd = fwd;
	if (fabs(dot(cam->fwd, world_up)) > 0.999)
		world_up = build_vec3(0.0, 0.0, -cam->fwd.y);
	cam->right = normalize(vec_product(world_up, cam->fwd, 0));
	cam->up = normalize(vec_product(cam->fwd, cam->right, 0));
	return (1);
}

int	rotate_selected(t_engine *eng, int key)
{
	t_cam		*c;
	t_object	*obj;

	c = &eng->scene.cam;
	if (eng->sel_light)
		return (0);
	if (!eng->sel_obj)
		return (rotate_cam(c, key));
	obj = (t_object *)eng->sel_obj->content;
	if (obj->shape.type == PLANE)
		return (rot_by_key(&obj->shape.data.plane.normal,
				c->up, c->right, key));
	if (obj->shape.type == CYLINDER)
		return (rot_by_key(&obj->shape.data.cylinder.leader_vec,
				c->up, c->right, key));
	return (0);
}

int	resize_selected(t_engine *eng, int key)
{
	t_object	*obj;
	double		*target;
	double		delta;

	if (!eng->sel_obj)
		return (0);
	obj = (t_object *)eng->sel_obj->content;
	if (obj->shape.type == PLANE)
		return (0);
	target = &obj->shape.data.sphere.diameter;
	if (obj->shape.type == CYLINDER)
		target = &obj->shape.data.cylinder.diameter;
	delta = (key == XK_plus || key == XK_equal || key == XK_KP_Add)
		* RESIZE_STEP - (key == XK_minus || key == XK_KP_Subtract)
		* RESIZE_STEP;
	if (obj->shape.type == CYLINDER && (key == XK_u || key == XK_j))
	{
		target = &obj->shape.data.cylinder.height;
		delta = RESIZE_STEP - 2.0 * RESIZE_STEP * (key == XK_j);
	}
	if (delta == 0.0 || *target + delta < MIN_DIM)
		return (0);
	*target += delta;
	return (1);
}
