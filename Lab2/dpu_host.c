#include <dpu.h>
#include "configure.h"
/* 註：該檔案是Host(CPU主機)控制DPU的相關程式碼，即分配DPU數量、將資料傳給DPU、啟動DPU運算、取回結果等等... */
#define ALIGN_UP(X, ALIGNMENT) (((X) + (ALIGNMENT) - 1) & ~((ALIGNMENT) - 1))
#define MRAM_ALIGNMENT 8

void DPU_calculate_hamming_distance(char strings[NUM_STRINGS][STRING_LENGTH], char input_string[STRING_LENGTH], int results[NUM_STRINGS])
{
    // 分配DPU數量與載入DPU程式碼

    struct dpu_set_t set, dpu;
    int dpu_id;
    DPU_ASSERT(dpu_alloc(NUM_DPUS, "backend=simulator", &set));
    
    DPU_ASSERT(dpu_load(set, "dpu_program", NULL));
    
    /* TODO:
            請完成該函式，以實現利用DPU來計算hamming distance，並在取回DPU結果值後寫進results。
            可以參考下面的流程:
            1. 將資料傳進DPU (例：strings、input_str以及其他你認為DPU需要的資料)
            2. 呼叫DPU計算hamming distance (請完成dpu_program.c)
            3. 取回結果並寫入results變數

            提示：由於strings是二維陣列，可能不太方便傳入DPU，你可以先把它展開成一維陣列後再傳入給DPU。
    */
    //flatten 2D array
    char str[10000];
    for(int i = 0;i<NUM_STRINGS;i++){

        for(int j = 0;j<STRING_LENGTH;j++){
            str[i*STRING_LENGTH + j] = strings[i][j];
            
        }
    }

    //calculate how many strings should one DPU deal with
    int size[NUM_DPUS];
    int base = NUM_STRINGS / NUM_DPUS;
    int remainder = NUM_STRINGS % NUM_DPUS;
    for(int i = 0;i < NUM_DPUS; i++){
        size[i] = base + (i == NUM_DPUS -1 ? remainder:0);
    }

    //copy random strings to DPU
    int accumulated_offset = 0;
    DPU_FOREACH(set, dpu, dpu_id){
        int sz = size[dpu_id];
        DPU_ASSERT(dpu_copy_to(dpu, "strings", 0, str + accumulated_offset, sizeof(char)*STRING_LENGTH*sz));
        accumulated_offset += STRING_LENGTH * sz;
    }

    //copy string size to DPU
    DPU_FOREACH(set, dpu, dpu_id){
        int sz = size[dpu_id];
        DPU_ASSERT(dpu_copy_to(dpu, "size", 0, &sz, sizeof(int)));
    }
    
    //copy input string to all DPUs
    DPU_ASSERT(dpu_broadcast_to(set, "input_string", 0, input_string, sizeof(char)* STRING_LENGTH, DPU_XFER_DEFAULT));
    
    DPU_ASSERT(dpu_launch(set, DPU_SYNCHRONOUS));


    //Get result from DPU
    int current_results_offset = 0;
    DPU_FOREACH(set, dpu, dpu_id){   
        int sz = size[dpu_id];
        size_t actual_size = (size_t)sz * sizeof(int);
        size_t aligned_size = ALIGN_UP(actual_size, MRAM_ALIGNMENT);
        DPU_ASSERT(dpu_copy_from(dpu, "results", 0, results + current_results_offset, aligned_size));
        current_results_offset += sz;
       
    }
    
    // 釋放DPU
    DPU_ASSERT(dpu_free(set));
}