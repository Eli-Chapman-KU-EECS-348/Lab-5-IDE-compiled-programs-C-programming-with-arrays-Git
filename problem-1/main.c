#include <stdio.h>
#include <stdlib.h>

static void print_aligned_row(const char *label, double value, int label_width) {
	printf("%-*s %.2f\n", label_width, label, value);
}

static void print_aligned_header(const char *left, const char *right, int label_width) {
	printf("%-*s %s\n", label_width, left, right);
}

int main(void) {
    const char *months[12] = {
		"January", "February", "March", "April", "May", "June",
		"July", "August", "September", "October", "November", "December"
	};

	const char *file_path = "samples/1.txt";
	FILE *file = fopen(file_path, "r");
	if (file == NULL) {
		perror("Could not open input file");
		return 1;
	}

	int capacity = 16;
	int count = 0;
	double *values = malloc((size_t)capacity * sizeof(double));
	if (values == NULL) {
		perror("Memory allocation failed");
		fclose(file);
		return 1;
	}

	double number;
	while (fscanf(file, "%lf", &number) == 1) {
		if (count == capacity) {
			capacity *= 2;
			double *resized = realloc(values, (size_t)capacity * sizeof(double));
			if (resized == NULL) {
				perror("Memory reallocation failed");
				free(values);
				fclose(file);
				return 1;
			}
			values = resized;
		}

		values[count] = number;
		count++;
	}

	fclose(file);

    if (count != 12) {
        printf("Invalid number of values: %d\n", count);
        free(values);
        return 0;
    }

	// Sales Report
	const int label_width = 28;
	printf("Monthly Sales Report for 2024\n\n");
	print_aligned_header("Month", "Sales", label_width);
	for (int i = 0; i < 12; i++) {
		print_aligned_row(months[i], values[i], label_width);
	}
	printf("\n");

	// Sales Summary Report
	double total_sales = 0.0;
	for (int i = 0; i < 12; i++) {
		total_sales += values[i];
	}
	
	double average_sales = total_sales / 12.0;
	double highest_sales = values[0];
	int highest_month_index = 0;
	double lowest_sales = values[0];
	int lowest_month_index = 0;

	for (int i = 1; i < 12; i++) {
		if (values[i] > highest_sales) {
			highest_sales = values[i];
			highest_month_index = i;
		}
		if (values[i] < lowest_sales) {
			lowest_sales = values[i];
			lowest_month_index = i;
		}
	}

	printf("Sales Summary Report\n\n");
	char highest_label[64];
	char lowest_label[64];
	print_aligned_row("Average Sales", average_sales, label_width);
	snprintf(highest_label, sizeof(highest_label), "Highest Sales (%s)", months[highest_month_index]);
	snprintf(lowest_label, sizeof(lowest_label), "Lowest Sales (%s)", months[lowest_month_index]);
	print_aligned_row(highest_label, highest_sales, label_width);
	print_aligned_row(lowest_label, lowest_sales, label_width);
	printf("\n");

	// Six-Month Moving Average Report
	printf("Six-Month Moving Average Report\n\n");
	for (int i = 0; i <= 6; i++) {
		double sum = 0.0;
		for (int j = i; j < i + 6; j++) {
			sum += values[j];
		}
		double moving_average = sum / 6.0;
		char range_label[64];
		snprintf(range_label, sizeof(range_label), "%s - %s", months[i], months[i + 5]);
		print_aligned_row(range_label, moving_average, label_width);
	}
	printf("\n");

	// Sales Report (Highest to Lowest)
	printf("Sales Report (Highest to Lowest)\n\n");
	print_aligned_header("Month", "Sales", label_width);

	int sorted_indices[12];
	for (int i = 0; i < 12; i++) {
		sorted_indices[i] = i;
	}

	for (int i = 0; i < 11; i++) {
		for (int j = i + 1; j < 12; j++) {
			if (values[sorted_indices[j]] > values[sorted_indices[i]]) {
				int temp = sorted_indices[i];
				sorted_indices[i] = sorted_indices[j];
				sorted_indices[j] = temp;
			}
		}
	}

	for (int i = 0; i < 12; i++) {
		int month_index = sorted_indices[i];
		print_aligned_row(months[month_index], values[month_index], label_width);
	}

	free(values);
	return 0;
}
