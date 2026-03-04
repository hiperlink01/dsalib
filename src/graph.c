#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//--------------//
//ADJACENCY MATRIX
//--------------//

//ATIVIDADE 0.1.c//

typedef struct adjacencymatrix{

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

	return new;
	}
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

typedef struct node {

	int node_id;
	struct node *next;

} Node;


typedef struct adjacencylist {

	int qtt_nodes;
	Node *nodes;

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

void adjacency_list_set_relationship(AdjacencyList* graph, int node_a, int node_b, bool relationship){

	if (relationship == true){

		Node* seeker = &(graph->nodes[node_a]);

		do {
			
			if (seeker->node_id == node_b) {return;}	
			else { seeker = seeker->next; }

		} while (seeker->next != NULL);

		seeker->node_id = node_b;
		seeker->next = (Node*)malloc(sizeof(Node));
		seeker->next->next = NULL;
		seeker->next->node_id = -1;

		if (node_a != node_b){
			
			Node* seeker = &(graph->nodes[node_b]);

			do {
				
				if (seeker->node_id == node_a) {return;}	
				else { seeker = seeker->next; }

			} while (seeker->next != NULL);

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
}
