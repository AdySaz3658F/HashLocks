// Pseudocode for Secure Element operations (se_* functions)

// During manufacturing:
HAL_StatusTypeDef provision_blackbox_key() {
    // Generate a random AES-128 key inside the Secure Element
    uint16_t key_handle = 0;
    return se_generate_key(SLOT_BLACKBOX, KEY_TYPE_AES, &key_handle);
}

// Encryption using the Secure Element
HAL_StatusTypeDef se_aes_gcm_encrypt(uint16_t key_handle, uint8_t *nonce, size_t nonce_len,
                                     uint8_t *plaintext, size_t pt_len,
                                     uint8_t *aad, size_t aad_len,
                                     uint8_t *ciphertext, uint8_t *auth_tag) {
    // This function uses the ATECC608A's command set to perform
    // AES-GCM encryption internally without revealing the key.
    // Implementation specifics depend on the SE's library.
    return HAL_OK;
}