#include <openssl/aes.h>
#include <openssl/evp.h>
#include <openssl/err.h>


int decrypt_log_entry(uint8_t *key, stored_entry_t *stored_entry, log_entry_t *decrypted_entry){
    	EVP_CIPHER_CTX *ctx;
    	int len;
    	int plaintext_len;

    
    	if (!(ctx = EVP_CIPHER_CTX_new())) {
        	return -1; 
    	}

   
    	if (EVP_DecryptInit_ex(ctx, EVP_aes_128_gcm(), NULL, NULL, NULL) != 1) {
        	EVP_CIPHER_CTX_free(ctx);
        	return -2;
    	}

    
    	if (EVP_DecryptInit_ex(ctx, NULL, NULL, key, stored_entry->nonce) != 1) {
        	EVP_CIPHER_CTX_free(ctx);
        	return -3; 
    	}

    
    	if (EVP_DecryptUpdate(ctx, (uint8_t*)decrypted_entry, &len, stored_entry->ciphertext, sizeof(log_entry_t)) != 1) {
        	EVP_CIPHER_CTX_free(ctx);
        	return -4;
    	}
    	plaintext_len = len;

   
    	if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, GCM_TAG_SIZE, stored_entry->auth_tag) != 1) {
        	EVP_CIPHER_CTX_free(ctx);
        	return -5;
    	}

   
    	if (EVP_DecryptFinal_ex(ctx, (uint8_t*)decrypted_entry + len, &len) <= 0) {
        	EVP_CIPHER_CTX_free(ctx);
        	return -6; 
    	}
    	plaintext_len += len;

    
    	EVP_CIPHER_CTX_free(ctx);

    	if (decrypted_entry->checksum != calculate_crc16((uint8_t*)decrypted_entry, sizeof(log_entry_t) - sizeof(decrypted_entry->checksum))) {
        	return -7; 
    	}

    	return plaintext_len; 
}
