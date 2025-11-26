#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_DATA_POINTS 1000
#define PLOT_WIDTH 2400
#define PLOT_HEIGHT 1600
#define MARGIN 120
#define PLOT_AREA_WIDTH (PLOT_WIDTH - 2 * MARGIN)
#define PLOT_AREA_HEIGHT (PLOT_HEIGHT - 2 * MARGIN)

typedef struct {
    double time;
    double min_diameter;
    double max_diameter;
    double avg_diameter;
    int active_count;
} DataPoint;

typedef struct {
    unsigned char r, g, b;
} Color;

static unsigned char* pixel_buffer = NULL;

Color create_color(unsigned char r, unsigned char g, unsigned char b) {
    Color c;
    c.r = r;
    c.g = g;
    c.b = b;
    return c;
}

void set_pixel(int x, int y, Color color) {
    if (x >= 0 && x < PLOT_WIDTH && y >= 0 && y < PLOT_HEIGHT) {
        int idx = (y * PLOT_WIDTH + x) * 3;
        pixel_buffer[idx] = color.r;
        pixel_buffer[idx + 1] = color.g;
        pixel_buffer[idx + 2] = color.b;
    }
}

void draw_line(int x0, int y0, int x1, int y1, Color color) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx - dy;
    
    while (1) {
        set_pixel(x0, y0, color);
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void draw_rectangle(int x0, int y0, int width, int height, Color color) {
    for (int y = y0; y < y0 + height; y++) {
        for (int x = x0; x < x0 + width; x++) {
            set_pixel(x, y, color);
        }
    }
}

void draw_text(int x, int y, const char* text, Color color) {
    // Direct bitmap font for numbers (5x7 pixels each)
    const int font[10][7][5] = {
        { // 0
            {0,1,1,1,0},
            {1,0,0,0,1},
            {1,0,0,1,1},
            {1,0,1,0,1},
            {1,1,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,0}
        },
        { // 1
            {0,0,1,0,0},
            {0,1,1,0,0},
            {0,0,1,0,0},
            {0,0,1,0,0},
            {0,0,1,0,0},
            {0,0,1,0,0},
            {0,1,1,1,0}
        },
        { // 2
            {0,1,1,1,0},
            {1,0,0,0,1},
            {0,0,0,0,1},
            {0,0,0,1,0},
            {0,0,1,0,0},
            {0,1,0,0,0},
            {1,1,1,1,1}
        },
        { // 3
            {0,1,1,1,0},
            {1,0,0,0,1},
            {0,0,0,0,1},
            {0,0,1,1,0},
            {0,0,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,0}
        },
        { // 4
            {0,0,0,1,0},
            {0,0,1,1,0},
            {0,1,0,1,0},
            {1,0,0,1,0},
            {1,1,1,1,1},
            {0,0,0,1,0},
            {0,0,0,1,0}
        },
        { // 5
            {1,1,1,1,1},
            {1,0,0,0,0},
            {1,1,1,1,0},
            {0,0,0,0,1},
            {0,0,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,0}
        },
        { // 6
            {0,0,1,1,0},
            {0,1,0,0,0},
            {1,0,0,0,0},
            {1,1,1,1,0},
            {1,0,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,0}
        },
        { // 7
            {1,1,1,1,1},
            {0,0,0,0,1},
            {0,0,0,1,0},
            {0,0,1,0,0},
            {0,1,0,0,0},
            {0,1,0,0,0},
            {0,1,0,0,0}
        },
        { // 8
            {0,1,1,1,0},
            {1,0,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,0},
            {1,0,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,0}
        },
        { // 9
            {0,1,1,1,0},
            {1,0,0,0,1},
            {1,0,0,0,1},
            {0,1,1,1,1},
            {0,0,0,0,1},
            {0,0,0,1,0},
            {0,1,1,0,0}
        }
    };
    
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= '0' && text[i] <= '9') {
            int digit = text[i] - '0';
            for (int row = 0; row < 7; row++) {
                for (int col = 0; col < 5; col++) {
                    if (font[digit][row][col]) {
                        set_pixel(x + i * 6 + col, y + row, color);
                    }
                }
            }
        } else if (text[i] == '.') {
            set_pixel(x + i * 6 + 2, y + 6, color);
        } else if (text[i] == '-') {
            for (int col = 1; col < 4; col++) {
                set_pixel(x + i * 6 + col, y + 3, color);
            }
        }
    }
}

void draw_string(int x, int y, const char* text, Color color) {
    // Simple 3x5 font for basic letters
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        int px = x + i * 4;
        
        switch(c) {
            case 'A':
                set_pixel(px+1, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color);
                set_pixel(px+2, y+3, color); set_pixel(px, y+4, color); set_pixel(px+1, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'C':
                set_pixel(px+1, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px, y+3, color); set_pixel(px+1, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'D':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px, y+4, color); set_pixel(px+1, y+4, color);
                break;
            case 'E':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px, y+3, color); set_pixel(px, y+4, color); set_pixel(px+1, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'F':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px, y+3, color); set_pixel(px, y+4, color);
                break;
            case 'G':
                set_pixel(px+1, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px+1, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'I':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px+2, y, color); set_pixel(px+1, y+1, color);
                set_pixel(px+1, y+2, color); set_pixel(px+1, y+3, color); set_pixel(px, y+4, color); set_pixel(px+1, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'L':
                set_pixel(px, y, color); set_pixel(px, y+1, color); set_pixel(px, y+2, color); set_pixel(px, y+3, color);
                set_pixel(px, y+4, color); set_pixel(px+1, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'M':
                set_pixel(px, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color); set_pixel(px+1, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'N':
                set_pixel(px, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color); set_pixel(px+1, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+1, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+1, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'O':
                set_pixel(px+1, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px+1, y+4, color);
                break;
            case 'P':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color);
                set_pixel(px+2, y+1, color); set_pixel(px, y+2, color); set_pixel(px+1, y+2, color); set_pixel(px+2, y+2, color);
                set_pixel(px, y+3, color); set_pixel(px, y+4, color);
                break;
            case 'R':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color);
                set_pixel(px+2, y+1, color); set_pixel(px, y+2, color); set_pixel(px+1, y+2, color); set_pixel(px+2, y+2, color);
                set_pixel(px, y+3, color); set_pixel(px+1, y+3, color); set_pixel(px+2, y+3, color); set_pixel(px, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'S':
                set_pixel(px+1, y, color); set_pixel(px, y+1, color); set_pixel(px+1, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+1, y+2, color); set_pixel(px+2, y+3, color); set_pixel(px+1, y+4, color); set_pixel(px, y+4, color); set_pixel(px+1, y+4, color);
                break;
            case 'T':
                set_pixel(px, y, color); set_pixel(px+1, y, color); set_pixel(px+2, y, color); set_pixel(px+1, y+1, color);
                set_pixel(px+1, y+2, color); set_pixel(px+1, y+3, color); set_pixel(px+1, y+4, color);
                break;
            case 'U':
                set_pixel(px, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px+1, y+4, color);
                break;
            case 'V':
                set_pixel(px, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px+1, y+3, color); set_pixel(px+1, y+4, color);
                break;
            case 'W':
                set_pixel(px, y, color); set_pixel(px+2, y, color); set_pixel(px, y+1, color); set_pixel(px+2, y+1, color);
                set_pixel(px, y+2, color); set_pixel(px+1, y+2, color); set_pixel(px+2, y+2, color); set_pixel(px, y+3, color); set_pixel(px+2, y+3, color);
                set_pixel(px, y+4, color); set_pixel(px+2, y+4, color);
                break;
            case 'Y':
                set_pixel(px, y, color); set_pixel(px+2, y, color); set_pixel(px+1, y+1, color); set_pixel(px+1, y+2, color); set_pixel(px+1, y+3, color); set_pixel(px+1, y+4, color);
                break;
            case ' ':
                // Space - just skip
                break;
            case '.':
                set_pixel(px+1, y+4, color);
                break;
            case '-':
                set_pixel(px, y+2, color); set_pixel(px+1, y+2, color); set_pixel(px+2, y+2, color);
                break;
            default:
                // Draw a box for unknown characters
                for (int py = 0; py < 5; py++) {
                    for (int px2 = 0; px2 < 3; px2++) {
                        set_pixel(px + px2, y + py, color);
                    }
                }
                break;
        }
    }
}

void draw_grid() {
    Color grid_color = create_color(200, 200, 200);
    Color axis_color = create_color(0, 0, 0);
    
    // Clear background
    draw_rectangle(0, 0, PLOT_WIDTH, PLOT_HEIGHT, create_color(255, 255, 255));
    
    // Draw plot area background
    draw_rectangle(MARGIN, MARGIN, PLOT_AREA_WIDTH, PLOT_AREA_HEIGHT, create_color(248, 248, 248));
    
    // Draw grid lines and labels
    for (int i = 0; i <= 20; i++) {
        int x = MARGIN + (i * PLOT_AREA_WIDTH) / 20;
        int y = MARGIN + (i * PLOT_AREA_HEIGHT) / 20;
        
        draw_line(x, MARGIN, x, MARGIN + PLOT_AREA_HEIGHT, grid_color);
        draw_line(MARGIN, y, MARGIN + PLOT_AREA_WIDTH, y, grid_color);
        
        // Add tick marks
        draw_line(x, MARGIN + PLOT_AREA_HEIGHT, x, MARGIN + PLOT_AREA_HEIGHT + 10, axis_color);
        draw_line(MARGIN - 10, y, MARGIN, y, axis_color);
    }
    
    // Draw axes
    draw_line(MARGIN, MARGIN, MARGIN, MARGIN + PLOT_AREA_HEIGHT, axis_color);
    draw_line(MARGIN, MARGIN + PLOT_AREA_HEIGHT, MARGIN + PLOT_AREA_WIDTH, MARGIN + PLOT_AREA_HEIGHT, axis_color);
    
    // Draw axis labels
    draw_string(MARGIN + 20, MARGIN - 40, "Grain Statistics", create_color(0, 0, 0));
    draw_string(MARGIN + PLOT_AREA_WIDTH/2 - 60, PLOT_HEIGHT - 40, "Time", create_color(0, 0, 0));
    
    // Y-axis label (rotated would be complex, so just place it vertically)
    draw_string(20, MARGIN + PLOT_AREA_HEIGHT/2, "Diameter", create_color(0, 0, 0));
}

void init_pixel_buffer() {
    if (!pixel_buffer) {
        pixel_buffer = malloc(PLOT_WIDTH * PLOT_HEIGHT * 3);
        if (!pixel_buffer) {
            printf("Error: Could not allocate pixel buffer\n");
            exit(1);
        }
    }
}

void cleanup_pixel_buffer() {
    if (pixel_buffer) {
        free(pixel_buffer);
        pixel_buffer = NULL;
    }
}

void plot_data(DataPoint* data, int count, const char* filename) {
    if (count == 0) return;
    
    init_pixel_buffer();
    draw_grid();
    
    // Find data ranges
    double min_time = data[0].time;
    double max_time = data[count - 1].time;
    double min_diameter = data[0].min_diameter;
    double max_diameter = data[0].max_diameter;
    double min_active = 0;
    double max_active = data[0].active_count;
    
    for (int i = 1; i < count; i++) {
        if (data[i].min_diameter < min_diameter) min_diameter = data[i].min_diameter;
        if (data[i].max_diameter > max_diameter) max_diameter = data[i].max_diameter;
        if (data[i].active_count > max_active) max_active = data[i].active_count;
    }
    
    // Add some padding to ranges
    double diameter_range = max_diameter - min_diameter;
    min_diameter -= diameter_range * 0.05;
    max_diameter += diameter_range * 0.05;
    
    // Plot diameters
    Color min_color = create_color(0, 0, 255);    // Blue
    Color avg_color = create_color(0, 255, 0);    // Green
    Color max_color = create_color(255, 0, 0);    // Red
    Color active_color = create_color(255, 165, 0); // Orange
    
    for (int i = 0; i < count - 1; i++) {
        int x1 = MARGIN + (int)((data[i].time - min_time) / (max_time - min_time) * PLOT_AREA_WIDTH);
        int x2 = MARGIN + (int)((data[i + 1].time - min_time) / (max_time - min_time) * PLOT_AREA_WIDTH);
        
        int y_min1 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i].min_diameter - min_diameter) / (max_diameter - min_diameter) * PLOT_AREA_HEIGHT);
        int y_min2 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i + 1].min_diameter - min_diameter) / (max_diameter - min_diameter) * PLOT_AREA_HEIGHT);
        
        int y_avg1 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i].avg_diameter - min_diameter) / (max_diameter - min_diameter) * PLOT_AREA_HEIGHT);
        int y_avg2 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i + 1].avg_diameter - min_diameter) / (max_diameter - min_diameter) * PLOT_AREA_HEIGHT);
        
        int y_max1 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i].max_diameter - min_diameter) / (max_diameter - min_diameter) * PLOT_AREA_HEIGHT);
        int y_max2 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i + 1].max_diameter - min_diameter) / (max_diameter - min_diameter) * PLOT_AREA_HEIGHT);
        
        int y_active1 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i].active_count - min_active) / (max_active - min_active) * PLOT_AREA_HEIGHT);
        int y_active2 = MARGIN + PLOT_AREA_HEIGHT - (int)((data[i + 1].active_count - min_active) / (max_active - min_active) * PLOT_AREA_HEIGHT);
        
        draw_line(x1, y_min1, x2, y_min2, min_color);
        draw_line(x1, y_avg1, x2, y_avg2, avg_color);
        draw_line(x1, y_max1, x2, y_max2, max_color);
        draw_line(x1, y_active1, x2, y_active2, active_color);
    }
    
    // Draw legend
    int legend_x = PLOT_WIDTH - 400;
    int legend_y = 80;
    
    draw_rectangle(legend_x - 20, legend_y - 20, 380, 200, create_color(255, 255, 255));
    
    draw_line(legend_x, legend_y + 20, legend_x + 60, legend_y + 20, min_color);
    draw_string(legend_x + 80, legend_y + 14, "Min Diameter", create_color(0, 0, 0));
    
    draw_line(legend_x, legend_y + 70, legend_x + 60, legend_y + 70, avg_color);
    draw_string(legend_x + 80, legend_y + 64, "Avg Diameter", create_color(0, 0, 0));
    
    draw_line(legend_x, legend_y + 120, legend_x + 60, legend_y + 120, max_color);
    draw_string(legend_x + 80, legend_y + 114, "Max Diameter", create_color(0, 0, 0));
    
    draw_line(legend_x, legend_y + 170, legend_x + 60, legend_y + 170, active_color);
    draw_string(legend_x + 80, legend_y + 164, "Active Count", create_color(0, 0, 0));
    
    // Write PPM file
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Could not open file %s\n", filename);
        cleanup_pixel_buffer();
        return;
    }
    
    fprintf(fp, "P6\n%d %d\n255\n", PLOT_WIDTH, PLOT_HEIGHT);
    fwrite(pixel_buffer, 1, PLOT_WIDTH * PLOT_HEIGHT * 3, fp);
    fclose(fp);
    
    cleanup_pixel_buffer();
}

int read_csv_data(const char* filename, DataPoint* data, int* count) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Could not open file %s\n", filename);
        return 0;
    }
    
    char line[256];
    *count = 0;
    
    // Skip header
    fgets(line, sizeof(line), fp);
    
    while (fgets(line, sizeof(line), fp) && *count < MAX_DATA_POINTS) {
        DataPoint* dp = &data[*count];
        if (sscanf(line, "%lf,%lf,%lf,%lf,%d", 
                   &dp->time, &dp->min_diameter, &dp->max_diameter, 
                   &dp->avg_diameter, &dp->active_count) == 5) {
            (*count)++;
        }
    }
    
    fclose(fp);
    return 1;
}

void plot_csv(const char* csv_filename) {
    // Generate output filename by replacing .csv with .ppm
    char ppm_filename[256];
    strncpy(ppm_filename, csv_filename, sizeof(ppm_filename) - 1);
    ppm_filename[sizeof(ppm_filename) - 1] = '\0';
    
    // Find the last dot and replace extension
    char* dot = strrchr(ppm_filename, '.');
    if (dot) {
        strcpy(dot, ".ppm");
    } else {
        strcat(ppm_filename, ".ppm");
    }
    
    DataPoint data[MAX_DATA_POINTS];
    int count = 0;
    
    if (!read_csv_data(csv_filename, data, &count)) {
        return;
    }
    
    printf("Plotting %s -> %s\n", csv_filename, ppm_filename);
    
    plot_data(data, count, ppm_filename);
    
    printf("✓ Plot saved: %s (%d data points)\n", ppm_filename, count);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        printf("Example: %s grain_statistics.csv\n", argv[0]);
        return 1;
    }
    
    plot_csv(argv[1]);
    return 0;
}