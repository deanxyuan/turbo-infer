#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "common/common.h"
#include "common/arg.h"
#include "llama.h"

int main(int argc, char **argv) {
    common_params params;

    // Parse command line (reuse llama.cpp's parser)
    if (!common_params_parse(argc, argv, params, LLAMA_EXAMPLE_COMMON)) {
        return 1;
    }

    // Initialize backend (required by llama.cpp)
    llama_backend_init();
    llama_numa_init(params.numa);

    // Load model
    auto model_params = common_model_params_to_llama(params);
    std::cout << "Loading model: " << params.model.path << "\n";
    auto * model = llama_model_load_from_file(params.model.path.c_str(), model_params);
    if (!model) {
        std::cerr << "Failed to load model\n";
        return 1;
    }

    const auto * vocab = llama_model_get_vocab(model);
    auto ctx_params = common_context_params_to_llama(params);
    auto * ctx = llama_init_from_model(model, ctx_params);
    if (!ctx) {
        std::cerr << "Failed to create context\n";
        llama_model_free(model);
        return 1;
    }

    // Simple chat loop
    std::string input;
    std::cout << "TurboInfer CLI (type 'quit' to exit)\n";
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, input);
        if (input == "quit") break;

        // Build prompt (simple user message)
        std::string prompt = "USER: " + input + "\nASSISTANT:";

        // Tokenize
        std::vector<llama_token> tokens(prompt.size() + 2);
        int n_tokens = llama_tokenize(vocab, prompt.data(), prompt.size(),
                                       tokens.data(), tokens.size(), true, false);
        if (n_tokens < 0) {
            std::cerr << "Tokenization failed\n";
            continue;
        }
        tokens.resize(n_tokens);

        // Evaluate prompt
        if (llama_decode(ctx, llama_batch_get_one(tokens.data(), tokens.size()))) {
            std::cerr << "llama_decode failed\n";
            continue;
        }

        // Generate response (max 128 tokens)
        for (int i = 0; i < 128; ++i) {
            auto * logits = llama_get_logits(ctx);
            auto n_vocab = llama_vocab_n_tokens(vocab);
            llama_token next_token = std::max_element(logits, logits + n_vocab) - logits;

            if (next_token == llama_vocab_eos(vocab)) break;

            // Print token
            char buf[256];
            int len = llama_token_to_piece(vocab, next_token, buf, sizeof(buf), 0, false);
            if (len > 0) {
                std::cout << std::string(buf, len) << std::flush;
            }

            // Decode next token
            if (llama_decode(ctx, llama_batch_get_one(&next_token, 1))) {
                break;
            }
        }
        std::cout << "\n";
    }

    // Cleanup
    llama_free(ctx);
    llama_model_free(model);
    llama_backend_free();

    return 0;
}