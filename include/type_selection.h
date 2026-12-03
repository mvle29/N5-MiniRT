/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_selection.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:44:43 by marvin            #+#    #+#             */
/*   Updated: 2026/11/30 15:44:43 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPE_SELECTION_H
# define TYPE_SELECTION_H

#include "cste_enum.h"
#include "type_engine.h"

/*enum e_request
{
	MOVE,
	ROTATE,
	CHANGE_COLOR,
	RESIZE,
	REQUEST_COUNT,
};*/

/*typedef struct	s_keymap
{
	int	keycode;
	int	(*try_keycode)(int keycode, enum e_type type);
	int	(*try_request)(enum e_request request, enum e_type type, void *value);
}	t_keymap;*/

/*typedef struct s_request
{
	enum e_request	request;
	int				(*try_request)(enum e_request request, enum e_type type, void *value);
}	t_request;*/
/*typedef struct	s_type_vt
{
	int			nb_keymaps;
	int		nb_requests;
	t_keymap	*keymaps;
	  t_request	*requests;
}	t_type_vt;*/

typedef struct s_engine	t_engine;
typedef struct s_selection	t_selection;
typedef int	(*t_fn_type_hook)(int keycode, t_engine *engine, t_selection *selection);

typedef struct	s_selection
{
	enum e_type		mode;
	void			*selection;
	t_fn_type_hook	type_hooks_vt[TYPE_COUNT];
	//t_type_vt		type_hook_vt[TYPE_COUNT];
}	t_selection;

// atttention : le mode de la selection ne peux pas etre CYLINDRE PLANE ou SPHERE, les fonctions associées
// a ces types peuvent etre uniquement appelees par type_hooks_vt[OBJ]

// la selection correspond au node de lst pour light et obj
// ou a la can du coup

#endif
