#include <stdio.h>
#include <string.h>
#include <gtk/gtk.h>
#include "window.h"
#include "calculator.h"
#include "glibconfig.h"

#define ROW_LEN 4
#define COL_LEN 5
#define MAX_EXPRESSION_LEN 100

static const char *keys[COL_LEN][5] = {
    {"7", "8", "9", "+", "D"},
    {"4", "5", "6", "-", "("},
    {"1", "2", "3", "×", ")"},
    {"C", "0", ".", "÷", "="}
};

static char expression[MAX_EXPRESSION_LEN];

typedef struct {
    GtkWidget *entry;
    GtkWidget *result_label;
} CalculatorUI;

static void equal (GtkButton *button, gpointer user_data) {
    char result_text[64];
    double result = 0.0;
    CalcStatus status = evaluate (expression, &result);

    if (status == CALC_INVALID_EXPR) {
        snprintf (result_text, sizeof (result_text), "%s", "Invalid Expression");
    } else if (status == CALC_INF) {
        snprintf (result_text, sizeof (result_text), "%s", "inf");
    } else {
        snprintf (result_text, sizeof (result_text), "%g", result);
    }

    CalculatorUI *ui = user_data;
    gtk_label_set_text (GTK_LABEL (ui->result_label), result_text);
}

static void clear (GtkButton *button, gpointer user_data) {
    expression[0] = '\0';
    
    CalculatorUI *ui = user_data;
    gtk_label_set_text (GTK_LABEL (ui->result_label), "");
    gtk_editable_set_text (GTK_EDITABLE (ui->entry), "");
}

static void delete (GtkButton *button, gpointer user_data) {
    int len = strlen (expression);
    expression[len - 1] = '\0';

    CalculatorUI *ui = user_data;
    gtk_editable_set_text (GTK_EDITABLE (ui->entry), expression);
}

static void append (GtkButton *button, gpointer user_data) {
    const char *key = gtk_button_get_label (button);
    if (strcmp (key, "×") == 0)
        key = "*";
    else if (strcmp (key, "÷") == 0)
        key = "/";
    strcat (expression, key);

    CalculatorUI *ui = user_data;
    gtk_editable_set_text (GTK_EDITABLE (ui->entry), expression);
}

void activate (GtkApplication *app, gpointer user_data) {
	GtkWidget *window;
	GtkWidget *box;
	GtkWidget *entry;
	GtkWidget *result_label;
	GtkWidget *board;

	window = gtk_application_window_new (app);
	gtk_window_set_title (GTK_WINDOW (window), "Calculator");
	gtk_window_set_default_size (GTK_WINDOW (window), 300, 300);

	box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
	gtk_window_set_child (GTK_WINDOW (window), box);

	//display the result of the expression
	result_label = gtk_label_new ("Result");
    gtk_widget_set_size_request (result_label, -1, 60);

	//display or edit the expression
	entry = gtk_entry_new ();
    
    //Context
    CalculatorUI *ui = g_new (CalculatorUI, 1);
    ui->entry = entry;
    ui->result_label = result_label;

	//the board
	board = gtk_grid_new ();
    gtk_widget_set_margin_start (board, 10);
    gtk_widget_set_margin_end (board, 10);
    gtk_widget_set_margin_top (board, 10);
    gtk_widget_set_margin_bottom (board, 10);
    gtk_grid_set_row_spacing (GTK_GRID (board), 5);
    gtk_grid_set_column_spacing (GTK_GRID (board), 5);
    for (int i = 0; i < ROW_LEN; i ++) {
        for (int j = 0; j < COL_LEN; j ++) {
            GtkWidget *button = gtk_button_new_with_label (keys[i][j]);
            gtk_widget_set_hexpand (button, TRUE);
            gtk_widget_set_vexpand (button, TRUE);
            gtk_grid_attach (GTK_GRID (board), button, j, i, 1, 1);

            if (strcmp (keys[i][j], "=") == 0) {
                g_signal_connect (button, "clicked", G_CALLBACK (equal), ui);
            } else if (strcmp (keys[i][j], "D") == 0) {
                g_signal_connect (button, "clicked", G_CALLBACK (delete), ui);
            } else if (strcmp (keys[i][j], "C") == 0) {
                g_signal_connect (button, "clicked", G_CALLBACK (clear), ui);
            } else {
                g_signal_connect (button, "clicked", G_CALLBACK (append), ui);
            }
        }
    }

	gtk_box_append (GTK_BOX (box), result_label);
	gtk_box_append (GTK_BOX (box), entry);
	gtk_box_append (GTK_BOX (box), board);

	gtk_window_present (GTK_WINDOW (window));
}
