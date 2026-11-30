/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cste_signals.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 11:34:55 by marvin            #+#    #+#             */
/*   Updated: 2026/11/26 11:34:55 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CSTE_SIGNALS_H
# define CSTE_SIGNALS_H

# define STR_DISPLAY_MODE "You're in the following mode : "
# define STR_CAM_MODE "CAMERA mode"
# define STR_OBJ_MODE "OBJECT mode"
# define STR_LIGHT_MODE "LIGHT mode"
# define STR_CHANGE_MODE "Press C to enter CAMERA mode, O to enter OBJECT \
mode, L to enter LIGHT mode"

# define STR_ENTER_MODIFY_MODE "Press ENTRY to enter MODIFY mode on your selection"
# define STR_ESCAPE_CURRENT_MODE "Press ESCAPE to escape your current mode. \n\
Default is CAMERA mode. \n\
Be careful : pressing ESCAPE while in CAMERA mode will end the program"

// General str to indicate controls for (most) selections in modify mode.
# define STR_SELECTION_INFO "Use WASD to move around your selection in the miniRT space!\n\
Press SPACE to move it up, and SHIFT to move it down."
# define STR_ROTATE_INFO "Press R to rotate your selection with your mouse"
# define STR_CHANGE_COLOR_INFO "Press C to change color"

// More precise string to indicate controls for specific selections, in modify mode.
# define STR_CYLINDER_DIAMETER "Press D to change your cylinder's diameter. Current value is : "
# define STR_CYLINDER_HEIGHT "Press H to change your cylinder's height. Current value is : "

# define STR_SPHERE_DIAMETER "Press D to change your sphere's diameter. Current value is : "

#endif
