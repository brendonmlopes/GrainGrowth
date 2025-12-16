#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <omp.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define NUM_NUCLEI 20
#define DOMAIN_SIZE 30.0
#define MAX_TIME 40.0
#define DT 0.00001
#define NUM_VERTICES 100
#define IMAGE_WIDTH 600
#define IMAGE_HEIGHT 600
#define FRAME_INTERVAL 500
#define GRID_SIZE 5
#define CELL_SIZE (DOMAIN_SIZE / GRID_SIZE)

typedef struct {
    double x, y;
} Point2D;

typedef struct {
    double x, y;
    double radius;
    double growth_rate;
    int active;
    Point2D vertices[NUM_VERTICES];
    int vertex_growth[NUM_VERTICES];
    unsigned char color[3];
} Nucleus;

typedef struct {
    int grain_indices[NUM_NUCLEI];
    int count;
} GridCell;

typedef struct {
    GridCell cells[GRID_SIZE][GRID_SIZE];
} SpatialGrid;

static unsigned char* pixel_buffer = NULL;
static SpatialGrid spatial_grid;

void init_pixel_buffer() {
    if (!pixel_buffer) {
        pixel_buffer = malloc(IMAGE_WIDTH * IMAGE_HEIGHT * 3);
        memset(pixel_buffer, 255, IMAGE_WIDTH * IMAGE_HEIGHT * 3);
    }
}

void cleanup_pixel_buffer() {
    if (pixel_buffer) {
        free(pixel_buffer);
        pixel_buffer = NULL;
    }
}

void init_spatial_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            spatial_grid.cells[i][j].count = 0;
        }
    }
}

void update_spatial_grid(Nucleus* nuclei) {
#pragma omp parallel for collapse(2)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            spatial_grid.cells[i][j].count = 0;
        }
    }
    
    for (int i = 0; i < NUM_NUCLEI; i++) {
        if (!nuclei[i].active) continue;
        
        int grid_x = (int)(nuclei[i].x / CELL_SIZE);
        int grid_y = (int)(nuclei[i].y / CELL_SIZE);
        
        if (grid_x >= 0 && grid_x < GRID_SIZE && grid_y >= 0 && grid_y < GRID_SIZE) {
            GridCell* cell = &spatial_grid.cells[grid_x][grid_y];
            if (cell->count < NUM_NUCLEI) {
                cell->grain_indices[cell->count++] = i;
            }
        }
    }
}

void get_nearby_grains(int grid_x, int grid_y, int* nearby, int* count) {
    *count = 0;
    
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int gx = grid_x + dx;
            int gy = grid_y + dy;
            
            if (gx >= 0 && gx < GRID_SIZE && gy >= 0 && gy < GRID_SIZE) {
                GridCell* cell = &spatial_grid.cells[gx][gy];
                for (int i = 0; i < cell->count; i++) {
                    if (*count < NUM_NUCLEI) {
                        nearby[(*count)++] = cell->grain_indices[i];
                    }
                }
            }
        }
    }
}

Point2D create_point(double x, double y) {
    Point2D p;
    p.x = x;
    p.y = y;
    return p;
}

double distance_squared(Point2D p1, Point2D p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return dx * dx + dy * dy;
}

double distance(Point2D p1, Point2D p2) {
    return sqrt(distance_squared(p1, p2));
}

double calculate_grain_diameter(Nucleus* nucleus) {
    double max_dist = 0.0;
    Point2D center = create_point(nucleus->x, nucleus->y);
    
    for (int i = 0; i < NUM_VERTICES; i++) {
        double dist = distance(center, nucleus->vertices[i]);
        if (dist > max_dist) {
            max_dist = dist;
        }
    }
    
    return 2.0 * max_dist;
}

double calculate_dead_vertex_percentage(Nucleus* nuclei) {
    int total_vertices = NUM_NUCLEI * NUM_VERTICES;
    int dead_vertices = 0;
    
    for (int i = 0; i < NUM_NUCLEI; i++) {
        for (int v = 0; v < NUM_VERTICES; v++) {
            if (nuclei[i].vertex_growth[v] == 0) {
                dead_vertices++;
            }
        }
    }
    
    return (double)dead_vertices / total_vertices;
}

double find_closest_dead_vertex_distance(Nucleus* nuclei, int grain_idx, int vertex_idx, Point2D pos) {
    double min_dist = INFINITY;
    
    for (int i = 0; i < NUM_NUCLEI; i++) {
        if (i == grain_idx) continue;
        
        for (int v = 0; v < NUM_VERTICES; v++) {
            if (nuclei[i].vertex_growth[v] == 0) {
                double dist = distance(pos, nuclei[i].vertices[v]);
                if (dist < min_dist) {
                    min_dist = dist;
                }
            }
        }
    }
    
    return min_dist;
}

void calculate_grain_statistics(Nucleus* nuclei, double* min_diameter, double* max_diameter, double* avg_diameter) {
    double total_diameter = 0.0;
    int count = 0;
    
    double local_min = INFINITY;
    double local_max = 0.0;
    
#pragma omp parallel for reduction(+:total_diameter, count) reduction(min:local_min) reduction(max:local_max)
    for (int i = 0; i < NUM_NUCLEI; i++) {
        double diameter = calculate_grain_diameter(&nuclei[i]);
        total_diameter += diameter;
        count++;
        
        if (diameter < local_min) {
            local_min = diameter;
        }
        if (diameter > local_max) {
            local_max = diameter;
        }
    }
    
    *min_diameter = local_min;
    *max_diameter = local_max;
    *avg_diameter = total_diameter / count;
}

int point_in_polygon(Point2D point, Point2D* vertices, int num_vertices) {
    int inside = 0;
    double x = point.x, y = point.y;
    
    for (int i = 0; i < num_vertices; i++) {
        int j = (i + 1) % num_vertices;
        double xi = vertices[i].x, yi = vertices[i].y;
        double xj = vertices[j].x, yj = vertices[j].y;
        
        if (((yi > y) != (yj > y)) && 
            (x < (xj - xi) * (y - yi) / (yj - yi) + xi)) {
            inside = !inside;
        }
    }
    return inside;
}

void get_bounding_box(Point2D* vertices, int num_vertices, double* x_min, double* y_min, double* x_max, double* y_max) {
    *x_min = vertices[0].x;
    *y_min = vertices[0].y;
    *x_max = vertices[0].x;
    *y_max = vertices[0].y;
    
    for (int i = 1; i < num_vertices; i++) {
        if (vertices[i].x < *x_min) *x_min = vertices[i].x;
        if (vertices[i].y < *y_min) *y_min = vertices[i].y;
        if (vertices[i].x > *x_max) *x_max = vertices[i].x;
        if (vertices[i].y > *y_max) *y_max = vertices[i].y;
    }
}

int bounding_box_collision(Point2D p1, double* box1, Point2D p2, double* box2) {
    return !(p1.x < box2[0] || p1.x > box2[2] || p1.y < box2[1] || p1.y > box2[3]);
}

void initialize_nuclei(Nucleus* nuclei) {
    srand(time(NULL));
    
#pragma omp parallel for
    for (int i = 0; i < NUM_NUCLEI; i++) {
        nuclei[i].x = ((double)rand() / RAND_MAX) * DOMAIN_SIZE;
        nuclei[i].y = ((double)rand() / RAND_MAX) * DOMAIN_SIZE;
        //nuclei[i].x = DOMAIN_SIZE * (i + 0.5) / NUM_NUCLEI;
        //nuclei[i].y = DOMAIN_SIZE / 2.0;
        nuclei[i].radius = 0.1 + ((double)rand() / RAND_MAX) * 0.2;
        nuclei[i].active = 1;
        //euler
        //
        nuclei[i].growth_rate = 1.0f/nuclei[i].radius;
        
        nuclei[i].color[0] = rand() % 256;
        nuclei[i].color[1] = rand() % 256;
        nuclei[i].color[2] = rand() % 256;
        
        for (int j = 0; j < NUM_VERTICES; j++) {
            double angle = 2.0 * M_PI * j / NUM_VERTICES;
            nuclei[i].vertices[j].x = nuclei[i].x + nuclei[i].radius * cos(angle);
            nuclei[i].vertices[j].y = nuclei[i].y + nuclei[i].radius * sin(angle);
            nuclei[i].vertex_growth[j] = 1;
        }
    }
}

int check_vertex_collision(Nucleus* nuclei, int grain_idx, int vertex_idx, Point2D new_pos, int end_scenario) {
    // Check wall collisions
    if (new_pos.x <= 0.0 || new_pos.x >= DOMAIN_SIZE || new_pos.y <= 0.0 || new_pos.y >= DOMAIN_SIZE) {
        return 1;
    }
    
    int grid_x = (int)(new_pos.x / CELL_SIZE);
    int grid_y = (int)(new_pos.y / CELL_SIZE);
    
    int nearby_grains[NUM_NUCLEI];
    int nearby_count = 0;
    get_nearby_grains(grid_x, grid_y, nearby_grains, &nearby_count);
    
    for (int idx = 0; idx < nearby_count; idx++) {
        int i = nearby_grains[idx];
        if (i != grain_idx && (nuclei[i].active || end_scenario)) {
            double box[4];
            get_bounding_box(nuclei[i].vertices, NUM_VERTICES, &box[0], &box[1], &box[2], &box[3]);
            
            if (new_pos.x >= box[0] && new_pos.x <= box[2] && new_pos.y >= box[1] && new_pos.y <= box[3]) {
                if (point_in_polygon(new_pos, nuclei[i].vertices, NUM_VERTICES)) {
                    return 1;
                }
            }
        }
    }
    
    // Enhanced collision detection for end scenario: check distance to dead vertices
    if (end_scenario) {
        double closest_dead_dist = find_closest_dead_vertex_distance(nuclei, grain_idx, vertex_idx, new_pos);
        double threshold = 0.2; // Minimum distance to prevent ghosting
        
        if (closest_dead_dist < threshold) {
            return 1;
        }
    }
    
    return 0;
}

void update_nuclei(Nucleus* nuclei) {
    update_spatial_grid(nuclei);
    
    // Check if we're in end scenario (>90% vertices dead)
    double dead_percentage = calculate_dead_vertex_percentage(nuclei);
    int end_scenario = (dead_percentage > 0.9);
    
#pragma omp parallel for
    for (int i = 0; i < NUM_NUCLEI; i++) {
        if (!nuclei[i].active) continue;
        
        int all_stopped = 1;
        Point2D center = create_point(nuclei[i].x, nuclei[i].y);
        
        for (int v = 0; v < NUM_VERTICES; v++) {
            if (nuclei[i].vertex_growth[v] == 1) {
                all_stopped = 0;
                
                Point2D vertex = nuclei[i].vertices[v];
                
                double dx = vertex.x - center.x;
                double dy = vertex.y - center.y;
                double norm = sqrt(dx*dx + dy*dy);
                
                if (norm > 0) {
                    dx /= norm;
                    dy /= norm;
                    
                    double growth_rate = 0.5 * nuclei[i].growth_rate;
                    Point2D new_pos = create_point(
                        vertex.x + dx * growth_rate * DT,
                        vertex.y + dy * growth_rate * DT
                    );
                    
                    if (check_vertex_collision(nuclei, i, v, new_pos, end_scenario)) {
                        nuclei[i].vertex_growth[v] = 0;
                    } else {
                        nuclei[i].vertices[v] = new_pos;
                    }
                }
            }
        }
        
        if (all_stopped) {
            nuclei[i].active = 0;
        }
    }
}

void write_ppm(const char* filename, Nucleus* nuclei) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }
    
    fprintf(fp, "P6\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    
    memset(pixel_buffer, 255, IMAGE_WIDTH * IMAGE_HEIGHT * 3);
    
    const double scale_x = IMAGE_WIDTH / DOMAIN_SIZE;
    const double scale_y = IMAGE_HEIGHT / DOMAIN_SIZE;
    
#pragma omp parallel for
    for (int i = 0; i < NUM_NUCLEI; i++) {
        
        for (int v = 0; v < NUM_VERTICES; v++) {
            int v_next = (v + 1) % NUM_VERTICES;
            
            Point2D p1 = nuclei[i].vertices[v];
            Point2D p2 = nuclei[i].vertices[v_next];
            
            int x1 = (int)(p1.x * scale_x);
            int y1 = (int)(p1.y * scale_y);
            int x2 = (int)(p2.x * scale_x);
            int y2 = (int)(p2.y * scale_y);
            
            int dx = abs(x2 - x1);
            int dy = abs(y2 - y1);
            int sx = x1 < x2 ? 1 : -1;
            int sy = y1 < y2 ? 1 : -1;
            int err = dx - dy;
            
            while (1) {
                if (x1 >= 0 && x1 < IMAGE_WIDTH && y1 >= 0 && y1 < IMAGE_HEIGHT) {
                    int idx = (y1 * IMAGE_WIDTH + x1) * 3;
#pragma omp critical
                    {
                        pixel_buffer[idx] = nuclei[i].color[0];
                        pixel_buffer[idx + 1] = nuclei[i].color[1];
                        pixel_buffer[idx + 2] = nuclei[i].color[2];
                    }
                }
                
                if (x1 == x2 && y1 == y2) break;
                
                int e2 = 2 * err;
                if (e2 > -dy) {
                    err -= dy;
                    x1 += sx;
                }
                if (e2 < dx) {
                    err += dx;
                    y1 += sy;
                }
            }
        }
        
        int cx = (int)(nuclei[i].x * scale_x);
        int cy = (int)(nuclei[i].y * scale_y);
        
        for (int y = -2; y <= 2; y++) {
            for (int x = -2; x <= 2; x++) {
                int px = cx + x;
                int py = cy + y;
                if (px >= 0 && px < IMAGE_WIDTH && py >= 0 && py < IMAGE_HEIGHT) {
                    int idx = (py * IMAGE_WIDTH + px) * 3;
#pragma omp critical
                    {
                        pixel_buffer[idx] = nuclei[i].color[0];
                        pixel_buffer[idx + 1] = nuclei[i].color[1];
                        pixel_buffer[idx + 2] = nuclei[i].color[2];
                    }
                }
            }
        }
    }
    
    fwrite(pixel_buffer, 1, IMAGE_WIDTH * IMAGE_HEIGHT * 3, fp);
    fclose(fp);
}

void write_statistics_csv(const char* filename, double time, double min_diameter, double max_diameter, double avg_diameter, int active_count) {
    static int first_write = 1;
    
    FILE* fp = fopen(filename, first_write ? "w" : "a");
    if (!fp) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }
    
    if (first_write) {
        fprintf(fp, "time,min_diameter,max_diameter,avg_diameter,active_count\n");
        first_write = 0;
    }
    
    fprintf(fp, "%.6f,%.6f,%.6f,%.6f,%d\n", time, min_diameter, max_diameter, avg_diameter, active_count);
    fclose(fp);
}

void create_video() {
    char command[1024];
    snprintf(command, sizeof(command), 
             "ffmpeg -framerate 10 -i frame_%%04d.ppm -c:v libx264 -pix_fmt yuv420p grain_growth.mp4 -y");
    printf("Creating video with command: %s\n", command);
    system(command);
    
    snprintf(command, sizeof(command), "rm frame_*.ppm");
    system(command);
}

int main() {
    Nucleus nuclei[NUM_NUCLEI];
    initialize_nuclei(nuclei);
    
    init_pixel_buffer();
    init_spatial_grid();
    
    printf("Starting grain growth simulation...\n");
    printf("Parameters: %d nuclei, domain size %.1f, max time %.1f\n", 
           NUM_NUCLEI, DOMAIN_SIZE, MAX_TIME);
    
    double time = 0.0;
    int frame_count = 0;
    int active_count = NUM_NUCLEI;
    
    while (time < MAX_TIME && active_count > 0) {
        update_nuclei(nuclei);
        
        if (frame_count % FRAME_INTERVAL == 0) {
            char filename[256];
            snprintf(filename, sizeof(filename), "frame_%04d.ppm", frame_count / FRAME_INTERVAL);
            write_ppm(filename, nuclei);
            
            double min_diameter, max_diameter, avg_diameter;
            calculate_grain_statistics(nuclei, &min_diameter, &max_diameter, &avg_diameter);
            write_statistics_csv("grain_statistics.csv", time, min_diameter, max_diameter, avg_diameter, active_count);
            
            printf("Time: %.2f, Frame: %d, Active nuclei: %d\n", time, frame_count / FRAME_INTERVAL, active_count);
        }
        
        active_count = 0;
        for (int i = 0; i < NUM_NUCLEI; i++) {
            if (nuclei[i].active) active_count++;
        }
        
        time += DT;
        frame_count++;
    }
    
    printf("Simulation complete. Creating video...\n");
    create_video();
    printf("Video saved as grain_growth.mp4\n");
    printf("Statistics saved to grain_statistics.csv\n");
    
    cleanup_pixel_buffer();
    
    return 0;
}
