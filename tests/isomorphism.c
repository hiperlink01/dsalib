#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../include/graph.h"

int main() {

    int qtt_nodes = 4;

    printf("--- ALLOCATING GRAPHS ---\n");

    // Allocate Matrices
    AdjacencyMatrix* m1 = adjacency_matrix(qtt_nodes);
    AdjacencyMatrix* m2 = adjacency_matrix(qtt_nodes);
    AdjacencyMatrix* m3 = adjacency_matrix(qtt_nodes);

    // Allocate Lists
    AdjacencyList* l1 = adjacency_list(qtt_nodes);
    AdjacencyList* l2 = adjacency_list(qtt_nodes);
    AdjacencyList* l3 = adjacency_list(qtt_nodes);

    printf("--- POPULATING EDGES ---\n\n");

    // ---------------------------------------------------------
    // GROUP 1 & 2: THE CYCLE GRAPHS (C4)
    // ---------------------------------------------------------
    
    // M1 / L1: Standard Cycle (0-1-2-3-0)
    adjacency_matrix_set_relationship(m1, 0, 1, true);
    adjacency_matrix_set_relationship(m1, 1, 2, true);
    adjacency_matrix_set_relationship(m1, 2, 3, true);
    adjacency_matrix_set_relationship(m1, 3, 0, true);

    adjacency_list_set_relationship(l1, 0, 1, true);
    adjacency_list_set_relationship(l1, 1, 2, true);
    adjacency_list_set_relationship(l1, 2, 3, true);
    adjacency_list_set_relationship(l1, 3, 0, true);

    // M2 / L2: Permuted Cycle (0-2-1-3-0) -> Structurally isomorphic to M1/L1
    adjacency_matrix_set_relationship(m2, 0, 2, true);
    adjacency_matrix_set_relationship(m2, 2, 1, true);
    adjacency_matrix_set_relationship(m2, 1, 3, true);
    adjacency_matrix_set_relationship(m2, 3, 0, true);

    adjacency_list_set_relationship(l2, 0, 2, true);
    adjacency_list_set_relationship(l2, 2, 1, true);
    adjacency_list_set_relationship(l2, 1, 3, true);
    adjacency_list_set_relationship(l2, 3, 0, true);


    // ---------------------------------------------------------
    // GROUP 3: THE STAR GRAPH (K1,3)
    // ---------------------------------------------------------
    
    // M3 / L3: Star Graph (Node 0 is the center connected to 1, 2, 3)
    adjacency_matrix_set_relationship(m3, 0, 1, true);
    adjacency_matrix_set_relationship(m3, 0, 2, true);
    adjacency_matrix_set_relationship(m3, 0, 3, true);

    adjacency_list_set_relationship(l3, 0, 1, true);
    adjacency_list_set_relationship(l3, 0, 2, true);
    adjacency_list_set_relationship(l3, 0, 3, true);


    // ---------------------------------------------------------
    // TESTING ISOMORPHISM
    // ---------------------------------------------------------
    
    printf("--- RUNNING TESTS ---\n");

    // Test 1: M1 == M2 (Expected: true)
    bool test_m1_m2 = is_isomorphic_matrix(m1, m2);
    printf("Test 1 (M1 == M2): %s\n", test_m1_m2 ? "PASSED (Isomorphic)" : "FAILED");

    // Test 2: M1 != M3 (Expected: false)
    bool test_m1_m3 = is_isomorphic_matrix(m1, m3);
    printf("Test 2 (M1 != M3): %s\n", !test_m1_m3 ? "PASSED (Not Isomorphic)" : "FAILED");

    // Test 3: L1 == L2 (Expected: true)
    bool test_l1_l2 = is_isomorphic_list(l1, l2);
    printf("Test 3 (L1 == L2): %s\n", test_l1_l2 ? "PASSED (Isomorphic)" : "FAILED");

    // Test 4: L1 != L3 (Expected: false)
    bool test_l1_l3 = is_isomorphic_list(l1, l3);
    printf("Test 4 (L1 != L3): %s\n", !test_l1_l3 ? "PASSED (Not Isomorphic)" : "FAILED");

    // Test 5: M3 == L3 (Expected: true)
    bool test_m3_l3 = is_isomorphic_mixed(m3, l3);
    printf("Test 5 (M3 == L3): %s\n", test_m3_l3 ? "PASSED (Isomorphic)" : "FAILED");


    // ---------------------------------------------------------
    // CLEANUP MEMORY
    // ---------------------------------------------------------
    printf("\n--- FREEING MEMORY ---\n");
    
    adjacency_matrix_free(m1);
    adjacency_matrix_free(m2);
    adjacency_matrix_free(m3);
    
    adjacency_list_free(l1);
    adjacency_list_free(l2);
    adjacency_list_free(l3);

    printf("Done!\n");

    return 0;
}