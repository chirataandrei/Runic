//CHIRATA ANDREI 313 CA
#include "utils.h"
#include "bitcheck.h"

int main(void)
{
	char *cmd, *curr_lsys = NULL, *curr_font = NULL, *tmp_lsys, *tmp_font;
	image *curr_img = NULL, *tmp_img;
	command_history hist;
	init_history(&hist);
	while ((cmd = read_command(stdin)) != NULL) {
		if (strcmp(cmd, "EXIT") == 0) {
			free(cmd);
			break;
		}
		command_type type = find(cmd);
		switch (type) {
		case REDO:
			exec_redo(&hist, &curr_img, &curr_lsys, &curr_font);
			break;
		case UNDO:
			exec_undo(&hist, &curr_img, &curr_lsys, &curr_font);
			break;
		case LSYSTEM:
			tmp_lsys = process_lsystem(cmd, 0);
			if (tmp_lsys) {
				add_command(&hist, cmd);
				free_lsys(curr_lsys);
				curr_lsys = tmp_lsys;
			}
			break;
		case DERIVE:
			if (curr_lsys)
				add_command(&hist, cmd);
			handle_derive(cmd, curr_lsys);
			break;
		case LOAD:
			tmp_img = load(cmd, 0);
			if (tmp_img) {
				add_command(&hist, cmd);
				free_ppm(curr_img);
				curr_img = tmp_img;
			}
			break;
		case SAVE:
			save_img(cmd, curr_img);
			break;
		case TURTLE:
			if (curr_lsys && curr_img)
				add_command(&hist, cmd);
			draw(cmd, curr_img, curr_lsys, 0);
			break;
		case FONT:
			tmp_font = load_font(cmd, 0);
			if (tmp_font) {
				add_command(&hist, cmd);
				free_f(curr_font);
				curr_font = tmp_font;
			}
			break;
		case TYPE:
			if (curr_font && curr_img)
				add_command(&hist, cmd);
			write(cmd, curr_font, curr_img, 0);
			break;
		case BITCHECK:
			bit_check(curr_img);
			break;
		case UNKNOWN:
			printf("Invalid command\n");
			break;
		default:
			break;
		}
		free(cmd);
	}
	free_all(curr_img, curr_lsys, curr_font, &hist);
	return 0;
}
