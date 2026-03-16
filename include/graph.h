#ifndef GRAPH
#define GRAPH

//**************//
//ADJACENCY MATRIX
//**************//

typedef struct adjacencymatrix AdjacencyMatrix;

AdjacencyMatrix* adjacency_matrix(int qtt_nodes);	

void adjacency_matrix_free(AdjacencyMatrix* graph);

void adjacency_matrix_set_relationship(AdjacencyMatrix* graph, int node_a, int node_b, bool relationship);

bool adjacency_matrix_get_relationship(AdjacencyMatrix* graph, int node_a, int node_b);

void adjacency_matrix_print(AdjacencyMatrix* graph);

//**************//
//ADJACENCY LIST//
//**************//

typedef struct node Node;


typedef struct adjacencylist AdjacencyList;

AdjacencyList* adjacency_list(int qtt_nodes);

void adjacency_list_free(AdjacencyList* graph);

void adjacency_list_set_relationship(AdjacencyList* graph, int node_a, int node_b, bool relationship);

bool adjacency_list_get_relationship(AdjacencyList* graph, int node_a, int node_b);

void adjacency_list_print(AdjacencyList* graph);

//**********//
//CONVERSION//
//**********//

AdjacencyMatrix* adjacency_list_convert_to_matrix(AdjacencyList* graph);

AdjacencyList* adjacency_matrix_convert_to_list(AdjacencyMatrix* graph);

bool is_isomorphic_matrix(AdjacencyMatrix* g1, AdjacencyMatrix* g2);

bool is_isomorphic_list(AdjacencyList* g1, AdjacencyList* g2);

bool is_isomorphic_mixed(AdjacencyMatrix* g1, AdjacencyList* g2);

#endif