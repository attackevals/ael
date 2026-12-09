cfg_select! {
    any(test, debug_assertions) => {
        use rsa::RsaPrivateKey;
    }
    _ => {}
}

use rsa::{RsaPublicKey};
use std::error::Error;
use std::fs;

use encryptliterals::{esl, encrypt_asset};

// For encrypting files in stream-mode or chunk-mode
const BUFFER_SIZE: usize = {
    #[cfg(not(test))] {
        8*1024
    }

    #[cfg(test)] {
        64
    }
};

// Stream-encrypt files that are 32KB or more
const STREAM_THRESHOLD: usize = {
    #[cfg(not(test))] {
        32*1024
    }

    #[cfg(test)] {
        128
    }
};

// For large files, this is the chunk size that we will iterate over and encrypt the first BUFFER_SIZE bytes
const LARGE_FILE_CHUNK_SIZE: usize = {
    #[cfg(not(test))] {
        1024*1024
    }

    #[cfg(test)] {
        256
    }
};

// Chunk-encrypt files that are 128MB or more
const CHUNK_THRESHOLD: usize = {
    #[cfg(not(test))] {
        128*1024*1024
    }

    #[cfg(test)] {
        2048
    }
};

encrypt_asset!("ENC_RSA_KEY", "assets\\rsa_public.pem", "80b555ba26b2b59cc3fb72026fe6578c38ce8794f966de575b00f988601e4002");

/*
 * aes_decrypt:
 *      About:
 *          Performs AES-256-CTR decryption.
 *      Result:
 *          Byte vector containing decrypted bytes, otherwise Error
 *      MITRE ATT&CK Techniques:
 *          T1140: Deobfuscate/Decode Files or Information 
 */
pub fn aes_decrypt(input:Vec<u8>, _key: [u8; 32]) -> Result<Vec<u8>, Box<dyn Error>> {
    // Removed for public release
    Ok(input)
}

// decrypt and parse embedded RSA public key
pub fn get_rsa_public_key() -> Result<RsaPublicKey, Box<dyn Error>> {
    // Removed for public release
    Err("Funtionality removed for public release")?
}

// decrypt and parse embedded RSA prvate key (debug-build only)
#[cfg(any(test, debug_assertions))]
pub fn get_rsa_private_key() -> Result<RsaPrivateKey, Box<dyn Error>> {
    // Removed for public release
    Err("Funtionality removed for public release")?
}

/**
 * encrypt:
 *      About:
 *          Encrypts target file with AES-256-CTR using randomly generated key.
 *          Base64-encodes and RSA-encrypts AES key.
 *          Appends IV and RSA-encrypted key to end of file.
 *          Appends extension to file name.
 *      Result:
 *          Empty result, otherwise error
 *      MITRE ATT&CK Techniques:
 *          T1486: Data Encrypted for Impact
 *      CTI:
 *          https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf
 *          https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion
 *          https://www.picussecurity.com/resource/blog/qilin-ransomware
 *          https://www.ahnlab.com/en/contents/content-center/35984
 */
pub fn encrypt(file_path: &String, _rsa_public_key: &RsaPublicKey, extension: &str) -> Result<(), Box<dyn Error>> {
    // Encryption removed for public release

    // Rename file
    let new_file_path = format!("{}.{}", file_path, extension);
    match fs::rename(&file_path, &new_file_path) {
        Ok(_) => {},
        Err(e) => {
            Err(format!("{}{}: {}", esl!("Failed to rename "), file_path, e))?
        }
    };
    Ok(())
}

/// Decrypts the file from `path` and removes the encryption extension - returns the new file path with the encryption extension stripped, or error
#[cfg(any(test, debug_assertions))]
pub fn decrypt(file_path: &String, _rsa_public_key: &RsaPublicKey, _rsa_private_key: &RsaPrivateKey) -> Result<String, Box<dyn Error>> {
    // Decryption removed for public release

    // Remove encryption extension
    let mut path_pieces = file_path.split(".").collect::<Vec<&str>>();
    path_pieces.pop();
    let ext_removed = path_pieces.join(".");
    match fs::rename(file_path, ext_removed.clone()) {
        Ok(_) => {},
        Err(error) => {
            Err(format!("{} {}: {}", esl!("Could not rename decrypted file"), file_path, error))?
        }
    }
    Ok(ext_removed)
}

// Encryption-related unit tests commented out for public release
/*
#[cfg(test)]
mod tests {
    use super::*;
    use std::fs::{create_dir, remove_dir_all, read, read_to_string, write};
    use std::path::Path;
    use hex_literal::hex;
    use serial_test::serial;

    /// Test decrypting small file in memory
    #[cfg(target_os = "windows")]
    #[test]
    #[serial]
    fn test_decrypt_small() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();

        let plaintext = b"hello world! this is my plaintext.";

        // IV: 3357121ebb5a29468bd861467596ce3d
        // key: 0x42 * 32
        let ciphertext = hex!("d293e5aa60ee0c7296a739a48658f639ece6170a5db5e92073b00528f643cf04031e3357121ebb5a29468bd861467596ce3d65a470ae8876442c30ee67773c2b4d7bf13d60686ab47bb8112adac70a877fd080c514ffe11c5b04558da70a3700e3d6d959ee090faef62e03b62c0f40bd7c1d98a8c8c505c732ba9b5750494f162a7e6609389659da77a93b9247cd2990b4b1a7d3d2b982930ddd81ca9796f2fe91ec8cb904d0e25481317c54e13a615b5333c786be176ed94192addfad08a9c33280a9c7797f852f29286991e1a200858291e089bd8550f209c92b4ff21fd1adbdde8724b80e3ceacb652cb1e31a73f14355c7e68859567b472f27f962c8a9fef279937cc165ea57918b1b4245f3112db83d76ef898f8ee597d09b602be862e51bc46b83a857b39e09b026d168c03d954c0edf11d417f84f7c5b1083b386c3c06bb7a96e96f009ee26425e99ce608135f575529d0257650834761322b11ded553be8ef0ad905841355049121ec104b49890f76d4b3d9a4a3d8684dfb68b6c1e3976c48bc328364838443e1c93a4e8ca705c5bca9acd699f29090e854e1ee65e33c04da44144aefc851cba615a23667f22e65d39077f20dc1fd9de4e07d8a2d497fd05383563b37046368d27d1b8162793af6b2f82eb29b2fde125c114c447d7e5dc00d41a635941a3eda4415d3e6acad614bc3f50f2ee9aa4a948af0c65629eda27752856700cbfd8bd83d6a2bdd60656fd8f9bca709c2b93eac2063cd4fa0a0d914ba8fcbdbbd516c3c033bf17e1933b0cd");

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path_with_extension.clone(), ciphertext).unwrap();

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read_to_string(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_bytes());

        remove_dir_all(dir).unwrap();
    }

    /// Test decrypting medium-sized file in place
    #[test]
    #[serial]
    fn test_decrypt_medium() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();

        let plaintext = b"Call me Ishmael. Some years ago- never mind how long precisely- having little or no money in my purse, and nothing particular to interest me on shore, I thought I would sail about a little and see the watery part of the world. It is a way I have of driving off the spleen and regulating the circulation. Whenever I find myself growing grim about the mouth; whenever it is a damp, drizzly November in my soul; whenever I find myself involuntarily pausing before coffin warehouses, and bringing up the rear of every funeral I meet; and especially whenever my hypos get such an upper hand of me, that it requires a strong moral principle to prevent me from deliberately stepping into the street, and methodically knocking people's hats off- then, I account it high time to get to sea as soon as I can. This is my substitute for pistol and ball. With a philosophical flourish Cato throws himself upon his sword; I quietly take to the ship. There is nothing surprising in this. If they but knew it, almost all men in their degree, some time or other, cherish very nearly the same feelings towards the ocean with me.";

        // IV: 3357121ebb5a29468bd861467596ce3d
        // key: 0x42 * 32
        let ciphertext = hex!("f997e5aa2fa31e3dadb835e8c749f27ebf95111418f8e96562ae1761f950c551575e3fe7ed0ae5cb24a0a1eb644b93f1c0257dd5290d224d331481e9742dacc23a3c5dc8783545fdb1fa2fdc534c53d15310e09e2ebef8421896b429652649ae79d35ceb290f777f627df1b15a92e2f6afc8943d9e0c3d3907d30a1ca1175c83d188aa4ef556b8210f22c01470907084018077c6e9585d43f8cede7cb6e7495bcd3ed4db5e99258f79ef120ba936b9b26dd7cf5072c20e5f2c46e9c89e713b90389eeb0ce3913ffa8433e7b2841e2324dfc939025fb8614a47ca8e953e98a90979535db86db200773c24cf78997bbe1f214678609020d7e9721ccd1203e0a09971aa1371bdd880c42425eae7044c496dc3d3cc22482a2aa5476b4cf0f28c9eea923aade662444cfffef089537ad95899c66e1e0d2bff0e34f8846fa9c898f3858bbebd2970ea0174dab0b08177b5188435b537fe0faa6a00294b3f23b48612e4b8dacea853b56baedd97ae24bc1e6230f33ffa48805c0a15db92e050cda6a6022f15a134d78db48a521855f30feee4d80a140d448049b946612ab7d9059a76d7746fa2cf20aaf268021bc1d089e7cc954747cc2d16b22a304351a3801c474a8152a4a43f99b1e0fb1d8e82d4c3eaedd58cd0176158f30c6ed7de59d2a9a695c7dd382d2d03a3643199d6ae2eee78cd01356aa20ce3086f889ad81b6751afb06f563fdce42df3bd1107ca13612a6ad2a84728c5371638dd6d2c3b0fc332bfac15a5886413b7b23d49118046add45dcf4c4154b79ec13644d97862d14cdc40e54bd61dec03a62788bd26420bb4a89307d5981610c651efce206c92583cb5e159439149af00c7395b5a0229c70be07fcda286a010533fbaade5ab73028ea2192d6232d64ecb68b4d1bcec7d95c6a43aa64a5c1e5d567f74fd54cb34324ec3b0818454631c10608e7008a0e3c1859d63c17ee914305d1be3901fc4dca8af526717aba3c2357cf96985e47afb9055387d8924e129e564b4f394fef2e1254f89ba4c94b4d5281bede68cc5450bc7faf41ef69524a09f93bf64451e42aa54ef63272c899ac521c08e7049451e246265967977910088d618a3473b6ba3b7fd72262279775221012bf358837a85b07ee5a0b904517a111bd6a4a746678e04974aa7eb070880dfbec091b0a32a141fb9d7fb15d7f103809e7b0a4d080624a16aae799315631e429c728c90877efe70690e7c332234cd929741b2f36e112feae144c8befdcf760bbc6b9ad063a4c042e39d8ecae16e5d64e31d33f29fb7f475bb0d6719db6886776a9f1dee17af2841f57bd66f04670709e8c944e5953155e8a6a983665af58f5708c7304ea22a99629af4e48a1a6b33e0c55886bb13143e8758449f80b437a09469fb453b29bbd440dc907cf26e5f9ded4fb47538fc1022566cb33727784613385fc7a7ad84283fb5b4f9a5dc17f3542a9f7f87f88b7d037ce673780bcbdca04314a206e1fe51c55d3bdc86644b342d1e445a83ec4fe6deb74911d2eb4f25a7486abe903ae46514eb31397ca8618764dbe83c3e883357121ebb5a29468bd861467596ce3d2886a7a09abe48ac3976056f875caaf6c288972e3d30b90b1d521b73a7d4cf439b3ac3346fda17b63b88c84a701bc138ed76cd036d5eb10e1be47f2d9429498adb4d3a0a2bd58ae490598045a847ef96d101a342e8ea68524720ade61d389a2d29799a8a483d2d825592732774cf7136f94a7e6d33a8ca0a2283da2a82bf15045ae697263ac9485409f6c32b4365821d0db8e52fbd5497185c85dd14d2c00f5ac51935ed9c3dcc70503025aeaff36ae64b6792a05ef8e4cfb39f6466ea4d53d7e7e298944f64a02f8dc17beb6a90c61afe6dee3ab0c63a48ad30866e37448c3f10d813880cd1d4299e803aa317e5f9d976b18cce61b839585be4f37a64b6e229252df94d4072b2afc98be55a359b660e2167424393296109c5d8ae49d5e025578d8dc2f8b3e7429b0c5e6215fb38b934223051665548d7938e9c58e730981a424c831ff0403e02cba91744110d3f1217ea01e8056104d28ea4fc852f472663ffc29b2b6aac4e9111a351c002ac0a26ef4d20bfeb9736b00690e6768b4d58e6922f1ee43b1e1de316ed0ca74f34cb82525960dff5c001ae569d966fdbed7b0e40ff41145d731f579d66d44d6038f0b2ae48d2be6124e852a4c10d094d645c140eb190325e8322a5dbe68dd3148b61fbe67427e8726da3399f81e1ff6d0c92964965c4b3cad41cc932a5644f16bfbd58036971c6f1dd27158fe3b1600034409ca6");

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path_with_extension.clone(), ciphertext).unwrap();

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read_to_string(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_bytes());

        remove_dir_all(dir).unwrap();
    }

    /// Test encrypt renames file and encrypts correctly for a small file (encryption in memory)
    #[test]
    #[serial]
    fn test_encrypt_small() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();

        let plaintext = b"hello world! this is my plaintext.";

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path.clone(), plaintext).unwrap();

        encrypt(&path, &public_key, "testextension").unwrap();
        assert!(Path::new(&path_with_extension).exists());
        assert!(!Path::new(&path).exists());

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read_to_string(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_bytes());

        remove_dir_all(dir).unwrap();
    }

    /// Test encrypt renames file and encrypts correctly for a medium file (encrypt in place)
    #[test]
    #[serial]
    fn test_encrypt_medium() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();
 
        let plaintext = b"Call me Ishmael. Some years ago- never mind how long precisely- having little or no money in my purse, and nothing particular to interest me on shore, I thought I would sail about a little and see the watery part of the world. It is a way I have of driving off the spleen and regulating the circulation. Whenever I find myself growing grim about the mouth; whenever it is a damp, drizzly November in my soul; whenever I find myself involuntarily pausing before coffin warehouses, and bringing up the rear of every funeral I meet; and especially whenever my hypos get such an upper hand of me, that it requires a strong moral principle to prevent me from deliberately stepping into the street, and methodically knocking people's hats off- then, I account it high time to get to sea as soon as I can. This is my substitute for pistol and ball. With a philosophical flourish Cato throws himself upon his sword; I quietly take to the ship. There is nothing surprising in this. If they but knew it, almost all men in their degree, some time or other, cherish very nearly the same feelings towards the ocean with me.";

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path.clone(), plaintext).unwrap();

        encrypt(&path, &public_key, "testextension").unwrap();
        assert!(Path::new(&path_with_extension).exists());
        assert!(!Path::new(&path).exists());

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read_to_string(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_bytes());

        remove_dir_all(dir).unwrap();
    }

    // test decrypt medium file -- exact multiple of buffer size 
    #[test]
    #[serial]
    fn test_decrypt_medium_exact_multiple() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();

        // IV: 3357121ebb5a29468bd861467596ce3d
        // key: 0x42 * 32
        let plaintext = [0x01; 256];
        let ciphertext = hex!("bbf788c70ecf7a1ce5ca5c84a72d9f519ec77f787cd9910102dd65409936ab7d76315b908979c4a74ccfc4ca0d25e5d0ad4b12b3087c5129517cf38d195580e3535c2aa017536490d98f5ab1376d3da2727f8ebf42d0972660b7dc46444a318f08a72f994d22561f0d18d0de34e78b9ec0aeb54cfe7f485165a7677cd23629edf0e0c53b9125dc537a03ac7051fe1fa573e919b58d757c0bd9bbb712c281202eec76f5ad30ed48ea589d7263c417d9d103a3ba7112e36337593384acbf1154f519ec8f68c2e4569ea54587c7e06d5b05aea94a777ed6066b32a3eab448f6da641c7c7cf0189368051d44ee0ef9039f57002f1817f401b98e5379be7a7488cfff3357121ebb5a29468bd861467596ce3d69d99f18a9bf2a9f9e0ddf109c3ebb1c40c059cdbb96b2f765bb9b5b7e9d20aa705bb31e79a6103d6598193dbe1f8e69e700551ea6cd2da5065be91373f2e0482cdf46e94334696d54d03f3aa3e0db05db2619b50fdfa86fd14e28bc2ffd01b2f3d77011da339a025bf0cf0bff97a1d5418500da74905cb9aaee2b45375f7c4fc34dc5729c8372a6c42d09aaa794697faf47aa472023f2aef712489b0cc87adf8927163b9decd4fbedd565bc072166dbac8504525b0b09c594e7a30f3cb059fade2fb78f549b0b8ff3b7dcb48f221256c3be835b0d2c4f523f28df5ae99401bbb6de77d3966799a8ac2ff5f73c8b613fbb87f2d7a1cf50f65cdaec4d2a5ddca8ccde004017d61b514ea8ef904448859ec51deef6383dec22caad579d040307ceb56ea0b72b391d46773230448d6f6be288e8690f3d2c0c02baa121c07c011924e047ee85748209773bda24ffebae8414d2b3f0bf8d9c0d22f26cb6ea40a73e45e0faa88bc67d88ec1ed9134e54154601ebd6ffb89910a7272788eb2d22598d8ebca826ec4263b2decf623a2b910e81486fc435e56a956fa94f3232062f6879cfd32da32020e5ae22db7177a2c1c75700247613a63e2cf18d2f9638e7cd9cbeeeb70e17bc0c6e07a75c6097e7f756efe3a47cd6991d35fe74a6dfdeb3d5f0d49cbe5a33c3157f7d74b4db726a24bf5e9ebb102eb208b69ea183c3e2a1beb08429");

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path_with_extension.clone(), ciphertext).unwrap();

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_slice());

        remove_dir_all(dir).unwrap();
    }


    // test encrypt medium file -- exact multiple of buffer size
    #[test]
    #[serial]
    fn test_encrypt_medium_exact_multiple() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();
        let plaintext = [0x01; 256];

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path.clone(), plaintext).unwrap();

        encrypt(&path, &public_key, "testextension").unwrap();
        assert!(Path::new(&path_with_extension).exists());
        assert!(!Path::new(&path).exists());

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_slice());

        remove_dir_all(dir).unwrap();
    }

    #[test]
    #[serial]
    fn test_decrypt_large_file() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();

        // IV: 3357121ebb5a29468bd861467596ce3d
        // key: 0x42 * 32
        let plaintext = [0x01; 2050];
        let ciphertext = hex!("bbf788c70ecf7a1ce5ca5c84a72d9f519ec77f787cd9910102dd65409936ab7d76315b908979c4a74ccfc4ca0d25e5d0ad4b12b3087c5129517cf38d195580e3
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
535c2aa017536490d98f5ab1376d3da2727f8ebf42d0972660b7dc46444a318f08a72f994d22561f0d18d0de34e78b9ec0aeb54cfe7f485165a7677cd23629ed
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
f0e0c53b9125dc537a03ac7051fe1fa573e919b58d757c0bd9bbb712c281202eec76f5ad30ed48ea589d7263c417d9d103a3ba7112e36337593384acbf1154f5
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
19ec8f68c2e4569ea54587c7e06d5b05aea94a777ed6066b32a3eab448f6da641c7c7cf0189368051d44ee0ef9039f57002f1817f401b98e5379be7a7488cfff
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
50c474169cade9a005579b8a6028264ca3bca9033b4e4cd12a0b39989deabf9ffb5e8c840a372e8b9390fc3b14b677b890077a624f886a47d9cc4ecea0f796a4
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
e7c6cf4d1d8d2012a9dec6e918d339e246dd5bdf6fc904745c6a4a4ad0a77e8accafa79272c302cab2f3d940cf3f0a45d2578869e07d6f75b7e3cd71a8d5ce79
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
5478d91598e3c3ee3e7b31802e868bf9666c2c36ee3dd47c405cdebd6afe01b3074eeaee47c29d0d2377b9a2ed8aabb42f28bb437bc645452322cbed64663be1
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
26d6cc50ff90839f7ae0f1b0e28883b2ebb878402e937f0abeb02da0cdd4b8e6bd57480c60d00c5effbec148cf0cbc204003c62d906c0ffbbbb67c4635d8d41c
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
2e1e
3357121ebb5a29468bd861467596ce3d
0f7be30a9d13062e59926404f91d431cbaee9ce3467c7da3454ed46ceca6749e0fa0619c8cfd6060b455a9ef036651cc841f91ee8479b03666e4af75c2ad7f4f7b40ccb99becd4f3006d4b42c77c0e18947e4391c62a3cfdcd41d7844fc837506899b43fa205e755ba5c3bce37fa8fa2fd0ca134f654f951351588e28e11f21ca9ce50b818d19175c5db0dcfb9b6a21c7144ab2709816f3f6512e75295942e5c86ccfdaeaf301dea437b068c8341262ad070e88392bd9bdeb1b0a29ab524c307a55c1ac29120c43b3b6a2fa82f8c7f4f767cba80c234356a51c5ba6b641888f68d28f7693bed145e023e86b890ffcdf7ab624c86d7004da4f7f7e31231ae18a6c189fe5c331eadef8e4bc786d9aefd3a9ce4eef7d87f846aaee11886ce1b8fa9b8a43956f25657f8645bf88a6979d04c9dc4f2688f900744aa3599ffebfa12e9f7c12e18dd25cd2aa8dd4432121f385d165474bdcbf0b879cffb930389d9978ff43ec50674bed6558bc0409d701227b5d586ea4369c4cb18eac83ba6eb53bbab25f8b7a2ec647bca26db0e23d4264947a610101311bae966c4b1033c2d4970d241bc7be7eb3a76c333f230f74d4e9130e755f6175c77f807ede354b145990a590e50f076a8c987977be2581936b66dfee53e2c051c6630f71078bee7b23a1ec817318ddbb4c92a2beccc40cce0b5422ba5ab59393c6b367e3243ed009a4c13ec");
        
        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path_with_extension.clone(), ciphertext).unwrap();

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_slice());

        remove_dir_all(dir).unwrap();
    }

    #[test]
    #[serial]
    fn test_encrypt_large() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();
 
        let plaintext = [0x01; 2050];

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path.clone(), plaintext).unwrap();

        encrypt(&path, &public_key, "testextension").unwrap();
        assert!(Path::new(&path_with_extension).exists());
        assert!(!Path::new(&path).exists());

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_slice());

        remove_dir_all(dir).unwrap();
    }

    #[test]
    #[serial]
    fn test_decrypt_large_file_exact_multiple() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();
 
        // IV: 3357121ebb5a29468bd861467596ce3d
        // key: 0x42 * 32
        let plaintext = [0x01; 2048];
        let ciphertext = hex!("bbf788c70ecf7a1ce5ca5c84a72d9f519ec77f787cd9910102dd65409936ab7d76315b908979c4a74ccfc4ca0d25e5d0ad4b12b3087c5129517cf38d195580e3
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
535c2aa017536490d98f5ab1376d3da2727f8ebf42d0972660b7dc46444a318f08a72f994d22561f0d18d0de34e78b9ec0aeb54cfe7f485165a7677cd23629ed
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
f0e0c53b9125dc537a03ac7051fe1fa573e919b58d757c0bd9bbb712c281202eec76f5ad30ed48ea589d7263c417d9d103a3ba7112e36337593384acbf1154f5
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
19ec8f68c2e4569ea54587c7e06d5b05aea94a777ed6066b32a3eab448f6da641c7c7cf0189368051d44ee0ef9039f57002f1817f401b98e5379be7a7488cfff
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
50c474169cade9a005579b8a6028264ca3bca9033b4e4cd12a0b39989deabf9ffb5e8c840a372e8b9390fc3b14b677b890077a624f886a47d9cc4ecea0f796a4
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
e7c6cf4d1d8d2012a9dec6e918d339e246dd5bdf6fc904745c6a4a4ad0a77e8accafa79272c302cab2f3d940cf3f0a45d2578869e07d6f75b7e3cd71a8d5ce79
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
5478d91598e3c3ee3e7b31802e868bf9666c2c36ee3dd47c405cdebd6afe01b3074eeaee47c29d0d2377b9a2ed8aabb42f28bb437bc645452322cbed64663be1
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
26d6cc50ff90839f7ae0f1b0e28883b2ebb878402e937f0abeb02da0cdd4b8e6bd57480c60d00c5effbec148cf0cbc204003c62d906c0ffbbbb67c4635d8d41c
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
01010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101010101
3357121ebb5a29468bd861467596ce3d
62e8cc305df20018680897c59b4124f8ed190ea79de4633720d2de53c388db89a0f71b54157d4d443eb17423cbf120497e6f83e4054510a8b07728a1337a2e09c8dbd23a1588381aa6160b2ecd11ce7d141638c94fae135ac6b4a12410b34bf3a09f10bcefe0034dc9ff4559286753c90780590474818b86974c8f98565bfcff9a08c776449103afce3624161276f6890ecc32593c23d45768590ea478dc72fe3da030f28387dc65223f3987cd82d0385078c7a2bc55681815ccab4be1f7906af54ad34c3a7c8757ab6ab69694e450ef0a37a2d46659dc7efea9ef8456d7cef1849617207d2129207f493beed4043865c615c8667530c919c1f098e6f93544d507010e3f5152ef3a49f85653bff4c82c5157fd90e79fabf56d2cba8648203c965b5dd75cfd9aabda842346de00ab86582e034979ddd96097641068e7564ba127ed623f5198e0a050d22c7f288056ed71472d56eb46faa4c4b3f4298844649c51df9881888e08d36d4aa527161195294d2e0d50bb7f45c72667f1d3790e1e29f1340d640ec3020aa70bcba37d5b6b672badb0cea5b0fa4d1342c1cf16a6a75694fbf4a1b310b7048b75a7bbc272a0b1c1fe856301858e55274902c2c7fbe84814d650761c7efe9e62d53a2e17177e2bcee2d1de2bb21be57b93d8eec4f9f5b0f6c3c46bfdf8dbc8d1876f5b802309e43ed30e6ab9f07b0be834c302fb46860a8f");
        
        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path_with_extension.clone(), ciphertext).unwrap();

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_slice());

        remove_dir_all(dir).unwrap();
    }

    #[test]
    #[serial]
    fn test_encrypt_large_exact_multiple() {
        let dir = ".\\qilintest";
        let path = String::from(".\\qilintest\\filetest.txt");
        let mut path_with_extension = path.clone();
        path_with_extension.push_str(".testextension");
        let private_key = get_rsa_private_key().unwrap();
        let public_key = get_rsa_public_key().unwrap();
 
        let plaintext = [0x01; 2048];

        if Path::new(dir).exists() {
            remove_dir_all(dir).unwrap();
        }
        create_dir(dir).unwrap();
        write(path.clone(), plaintext).unwrap();

        encrypt(&path, &public_key, "testextension").unwrap();
        assert!(Path::new(&path_with_extension).exists());
        assert!(!Path::new(&path).exists());

        // Decrypt to verify
        let result = decrypt(&path_with_extension, &public_key, &private_key).unwrap();
        assert_eq!(result, path);
        assert!(!Path::new(&path_with_extension).exists());
        assert!(Path::new(&path).exists());
        let decrypted_contents = read(&path).expect("Unable to read decrypted file");
        assert_eq!(plaintext, decrypted_contents.as_slice());

        remove_dir_all(dir).unwrap();
    }
}
*/