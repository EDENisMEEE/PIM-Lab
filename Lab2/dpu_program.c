#include <alloc.h>
#include <mram.h>
#include<stdio.h>
#include<string.h>
#include "configure.h"
/* 註：該檔案是DPU實際運行的程式碼，因此需要你撰寫DPU計算hamming distance的相關程式碼。 */

/* TODO :
        宣告你需要的MRAM或WRAM變數 (用於讓dpu_host.c輸入資料，以及讓DPU存放計算結果)
        以下是範例:
        // MRAM變數(總占用不超過64MB即可)
        __mram_noinit char strings[10000];  // 整理成1維後的字串資料
        __mram_noinit int results[100]; // 用於存放Hamming distance結果值

        // WRAM變數(總占用不超過64KB即可)
        __host char input_string[100];
        __host int size;    // 用於控制這顆DPU要計算的字串數
                            // 因為這次作業會使用4顆DPU，計算請求可以平分給這些DPU。
*/

//mram variable
__mram_noinit char strings[10000];
__mram_noinit int results[100];
//wram variable
__host char input_string[100];
__host int size;

int main()
{   
    /* TODO : 實現Hamming distance計算 */
    /* 提示：可以參考main.c裡的CPU_calculate_hamming_distance */
    __dma_aligned char str[10000];
    mram_read(strings, str, sizeof(char)*STRING_LENGTH*size);
    int sum;
    for(int i = 0; i< size; i++){
        sum = 0;
        for(int j = 0; j < (STRING_LENGTH); j++){
            if(str[i*STRING_LENGTH + j] != input_string[j]){
                sum ++;
            }
        }
        results[i] = sum;
        
    }
 
    return 0;
}
