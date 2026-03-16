#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//--------------//
//ADJACENCY MATRIX
//--------------//

//ATIVIDADE 0.1.c//

typedef struct AdjacencyMatrix{

	int qtt_nodes;
	bool** relationships;

} AdjacencyMatrix;

AdjacencyMatrix* adjacency_matrix(int qtt_nodes){

	AdjacencyMatrix* new = (AdjacencyMatrix*)malloc(sizeof(AdjacencyMatrix));

	new->qtt_nodes = qtt_nodes;
	new->relationships = (bool**)malloc(sizeof(bool*)*qtt_nodes);

	for (int i=0; i<qtt_nodes; i++){
	
		new->relationships[i] = (bool*)malloc(sizeof(bool)*qtt_nodes);

		for (int j=0; j<qtt_nodes; j++){
	
	 		new->relationships[i][j] = false;	
		}

	}

	return new;
}

void adjacency_matrix_free(AdjacencyMatrix* graph) {
    if (graph == NULL) return;
    for (int i = 0; i < graph->qtt_nodes; i++) {
        free(graph->relationships[i]);
    }
    free(graph->relationships);
    free(graph);
}

void adjacency_matrix_set_relationship(AdjacencyMatrix* graph, int node_a, int node_b, bool relationship){

	graph->relationships[node_a][node_b] = relationship;
	graph->relationships[node_b][node_a] = relationship;

}

bool adjacency_matrix_get_relationship(AdjacencyMatrix* graph, int node_a, int node_b){

	return graph->relationships[node_a][node_b];

}

void adjacency_matrix_print(AdjacencyMatrix* graph){

	printf("\n   ");	
	for (int i=0; i<graph->qtt_nodes; i++){	
		printf(" %d ", i);	
	}
	printf("\n");

	for (int i=0; i<graph->qtt_nodes; i++){
		
		printf("%d: ", i);	

		for (int j=0; j<graph->qtt_nodes; j++){
	
			printf("[%d]", graph->relationships[i][j]);	
	
		}

		printf("\n");	
	}
}

//**************//
//ADJACENCY LIST//
//**************//

//ATIVIDADE 0.2.c//

typedef struct Node {

	int node_id;
	struct Node *next;

} Node;

typedef struct AdjacencyList {

	int qtt_nodes;
	Node * nodes;

} AdjacencyList;

AdjacencyList* adjacency_list(int qtt_nodes){

	AdjacencyList* new = (AdjacencyList*)malloc(sizeof(AdjacencyList));

	new->qtt_nodes = qtt_nodes;
	new->nodes = (Node*)malloc(sizeof(Node)*qtt_nodes);

	for (int i=0; i<new->qtt_nodes; i++){
		new->nodes[i].next=NULL;
		new->nodes[i].node_id=-1;
	}

	return new;

}

void adjacency_list_free(AdjacencyList* graph){

	for (int i = 0; i<graph->qtt_nodes; i++){

		Node* current_node = graph->nodes[i].next;

		while (current_node != NULL) {
			Node* prev = current_node;
			current_node = current_node->next;
			free(prev);
		}
		
	}

	free(graph->nodes);

	free(graph);

}

void adjacency_list_set_relationship(AdjacencyList* graph, int node_a, int node_b, bool relationship){

	if (relationship == true){

		Node* seeker = &(graph->nodes[node_a]);

		while (seeker->next != NULL){
			
			if (seeker->node_id == node_b) {return;}	
			else { seeker = seeker->next; }
		}

		seeker->node_id = node_b;
		seeker->next = (Node*)malloc(sizeof(Node));
		seeker->next->next = NULL;
		seeker->next->node_id = -1;

		if (node_a != node_b){
			
			Node* seeker = &(graph->nodes[node_b]);

			while (seeker->next != NULL){
				
				if (seeker->node_id == node_a) {return;}	
				else { seeker = seeker->next; }
			}

			seeker->node_id = node_a;
			seeker->next = (Node*)malloc(sizeof(Node));
			seeker->next->next = NULL;
			seeker->next->node_id = -1;
		}
	}

	if (relationship == false) {

		Node* seeker = &(graph->nodes[node_a]);
		Node* prev = NULL;

		while (seeker->node_id != node_b){
		   if (seeker->next == NULL){return;}
		   else {
			   prev = seeker;
			   seeker = seeker->next;
		   }
		}

		prev->next = seeker->next;
		free(seeker);

		if (node_a != node_b){
			
			seeker = &(graph->nodes[node_b]);
			prev = NULL;

			while (seeker->node_id != node_a){
			   if (seeker->next == NULL){return;}
			   else {
				   prev = seeker;
				   seeker = seeker->next;
			   }
			}

			prev->next = seeker->next;
			free(seeker);
		}
	}
}

bool adjacency_list_get_relationship(AdjacencyList* graph, int node_a, int node_b){

	Node* seeker = &(graph->nodes[node_a]);

	while (seeker->node_id != -1) {
		if (seeker->node_id == node_b) { return true; }
		seeker = seeker->next;	
	}

   	seeker = &(graph->nodes[node_b]);

	while (seeker->node_id != -1) {
		if (seeker->node_id == node_a) { return true; }
		seeker = seeker->next;	
	}

	return false;
}

void adjacency_list_print(AdjacencyList* graph){

	printf("\n");

	for (int i=0; i<graph->qtt_nodes; i++){
	
		printf("[%d]:-", i);	
		
		Node* seeker = &(graph->nodes[i]);

		 while (seeker->next != NULL){	
			printf("-{%d}", seeker->node_id);
			seeker = seeker->next;	
		}
		
		printf("\n");	
	}
}

//**********//
//CONVERSION//
//**********//

//ATIVIDADE 0.3.c//
AdjacencyList* adjacency_matrix_convert_to_list(AdjacencyMatrix* graph){

	AdjacencyList* graph_in_list = adjacency_list(graph->qtt_nodes);	
	
	for (int i = 0; i < graph->qtt_nodes; i++){
		for (int j = i; j < graph->qtt_nodes; j++){
	
			adjacency_list_set_relationship (
				graph_in_list,
				i, j,
				adjacency_matrix_get_relationship (graph, i, j)
			);

		}
	}	

	return graph_in_list;
}

//ATIVIDADE 0.4.c//
AdjacencyMatrix* adjacency_list_convert_to_matrix(AdjacencyList* graph){

	AdjacencyMatrix* graph_in_matrix = adjacency_matrix(graph->qtt_nodes);	
	
	for (int i = 0; i < graph->qtt_nodes; i++){
		for (int j = i; j < graph->qtt_nodes; j++){
	
			adjacency_matrix_set_relationship (
				graph_in_matrix,
				i, j,
				adjacency_list_get_relationship (graph, i, j)
			);
		}
	}	

	return graph_in_matrix;
}

//******************//
//VERIFY ISOMORPHISM//
//******************//

//ATIVIDADE 0.5.c//

void _sort_degree_sequence(int* degrees, int n) {

	//insertion sort

    int i, key, j;
    for (i = 1; i < n; i++) {
        key = degrees[i]; // The element we are currently positioning
        j = i - 1;

        while (j >= 0 && degrees[j] > key) {
            degrees[j + 1] = degrees[j];
            j = j - 1;
        }
        degrees[j + 1] = key;
    }
}

// Calculates and returns a sorted array of degrees for all vertices in the matrix
int* _get_sorted_degrees(AdjacencyMatrix* graph) {

	
    int qtt_nodes = graph->qtt_nodes;
	int* degrees = (int*)malloc(sizeof(int) * qtt_nodes);
    
    for (int i = 0; i < qtt_nodes; i++) {
        degrees[i] = 0;
        for (int j = 0; j < qtt_nodes; j++) {
            if (adjacency_matrix_get_relationship(graph, i, j)) {
                degrees[i]++;
            }
        }
    }
    
    _sort_degree_sequence(degrees, qtt_nodes);
    return degrees;
}

// Utility function that uses backtracking to test permutations
bool _is_isomorphic_util(AdjacencyMatrix* g1, AdjacencyMatrix* g2, int* mapping, bool* used, int g1_vertex) {
	   
    int qtt_nodes = g1->qtt_nodes;

    if (g1_vertex == qtt_nodes) {
        return true; // All vertices mapped successfully
    }

    for (int g2_vertex = 0; g2_vertex < qtt_nodes; g2_vertex++) {
        if (!used[g2_vertex]) {
            bool valid_so_far = true;
            
            // Pruning: Check if mapping u -> v breaks edges with previously mapped vertices
            for (int prev_g1_vertex = 0; prev_g1_vertex < g1_vertex; prev_g1_vertex++) {
                int prev_g2_vertex = mapping[prev_g1_vertex];
                
                bool edge_g1 = adjacency_matrix_get_relationship(g1, g1_vertex, prev_g1_vertex);
                bool edge_g2 = adjacency_matrix_get_relationship(g2, g2_vertex, prev_g2_vertex);
                
                if (edge_g1 != edge_g2) {
                    valid_so_far = false;
                    break;
                }
            }

            if (valid_so_far) {
                mapping[g1_vertex] = g2_vertex;
                used[g2_vertex] = true;

                if (_is_isomorphic_util(g1, g2, mapping, used, g1_vertex + 1)) {
                    return true;
                }

                used[g2_vertex] = false; // Backtrack
            }
        }
    }
    return false;
}

// 1. Matrix vs Matrix
bool is_isomorphic_matrix(AdjacencyMatrix* g1, AdjacencyMatrix* g2) {
    // Fast-Fail 1: Vertex Count
    if (g1->qtt_nodes != g2->qtt_nodes) return false;

    int qtt_nodes = g1->qtt_nodes;
    if (qtt_nodes == 0) return true;

    // Fast-Fail 2: Degree Sequence (Implicitly checks edge count)
    int* degrees_g1 = _get_sorted_degrees(g1);
    int* degrees_g2 = _get_sorted_degrees(g2);
    
    for (int i = 0; i < qtt_nodes; i++) {
        if (degrees_g1[i] != degrees_g2[i]) {
            free(degrees_g1);
            free(degrees_g2);
            return false; // Degree sequences don't match
        }
    }
    free(degrees_g1);
    free(degrees_g2);

    // The Heavy Lifting
    int* mapping = (int*)malloc(sizeof(int) * qtt_nodes);
    bool* used = (bool*)malloc(sizeof(bool) * qtt_nodes);

    for (int i = 0; i < qtt_nodes; i++) {
        used[i] = false;
    }

    bool result = _is_isomorphic_util(g1, g2, mapping, used, 0);

    free(mapping);
    free(used);

    return result;
}

// 2. List vs List
bool is_isomorphic_list(AdjacencyList* g1, AdjacencyList* g2) {
    if (g1->qtt_nodes != g2->qtt_nodes) return false;

    AdjacencyMatrix* m1 = adjacency_list_convert_to_matrix(g1);
    AdjacencyMatrix* m2 = adjacency_list_convert_to_matrix(g2);

    bool result = is_isomorphic_matrix(m1, m2);

    adjacency_matrix_free(m1);
    adjacency_matrix_free(m2);

    return result;
}

// 3. Matrix vs List
bool is_isomorphic_mixed(AdjacencyMatrix* g1, AdjacencyList* g2) {
    if (g1->qtt_nodes != g2->qtt_nodes) return false;

    AdjacencyMatrix* m2 = adjacency_list_convert_to_matrix(g2);

    bool result = is_isomorphic_matrix(g1, m2);

    adjacency_matrix_free(m2);

    return result;
}