/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_render_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 18:03:26 by marvin            #+#    #+#             */
/*   Updated: 2026/12/31 16:35:49 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "fn_mlx.h"

void	my_pixel_put(t_mlx_img *img, t_vec2 pixel, int color)
{
	char	*addr;

	addr = img->addr + (((int)(pixel.x)*(img->bpp / 8)
				+ (int)(pixel.y)*img->ll));
	*(int *)addr = color;
}

void	swap_images(t_engine *engine)
{
	t_mlx_img	tmp;

	tmp = engine->cur;
	engine->cur = engine->next;
	engine->next = tmp;
	mlx_put_image_to_window(engine->mlx.mlx, engine->mlx.win, engine->cur.img, 0, 0);
}

static void	print_obj_state(t_object *o, char *prefix)
{
	if (o->shape.type == SPHERE)
		printf("%s SPHERE pos(%.1f, %.1f, %.1f) d=%.2f\n", prefix,
			o->origin.x, o->origin.y, o->origin.z,
			o->shape.data.sphere.diameter);
	else if (o->shape.type == PLANE)
		printf("%s PLANE pos(%.1f, %.1f, %.1f) dir(%.2f, %.2f, %.2f)\n",
			prefix, o->origin.x, o->origin.y, o->origin.z,
			o->shape.data.plane.normal.x, o->shape.data.plane.normal.y,
			o->shape.data.plane.normal.z);
	else
	{
		printf("%s CYLINDER pos(%.1f, %.1f, %.1f) ", prefix,
			o->origin.x, o->origin.y, o->origin.z);
		printf("dir(%.2f, %.2f, %.2f) d=%.2f h=%.2f\n",
			o->shape.data.cylinder.leader_vec.x,
			o->shape.data.cylinder.leader_vec.y,
			o->shape.data.cylinder.leader_vec.z,
			o->shape.data.cylinder.diameter, o->shape.data.cylinder.height);
	}
}

void	print_state(t_engine *eng, char *prefix)
{
	t_cam	*c;
	t_light	*l;

	if (!eng->sel_obj && !eng->sel_light)
	{
		c = &eng->scene.cam;
		printf("%s CAMERA pos(%.1f, %.1f, %.1f) dir(%.2f, %.2f, %.2f)\n",
			prefix, c->origin.x, c->origin.y, c->origin.z,
			c->fwd.x, c->fwd.y, c->fwd.z);
	}
	else if (eng->sel_light)
	{
		l = (t_light *)eng->sel_light->content;
		printf("%s LIGHT pos(%.1f, %.1f, %.1f)\n", prefix,
			l->origin.x, l->origin.y, l->origin.z);
	}
	else
		print_obj_state((t_object *)eng->sel_obj->content, prefix);
}
