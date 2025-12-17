#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>
#include <fstream>

#include "ReversiBoard.hpp"
#include "StaticReversiAI.hpp"
#include "XorShift.hpp"

template <typename T>
std::vector<int> argsort(const std::vector<T>& values) {
	std::vector<int> indices(values.size());
	for (int i = 0; i < values.size(); ++i) {
		indices[i] = i;
	}
	std::sort(indices.begin(), indices.end(),
			  [&values](int a, int b) { return values[a] < values[b]; });
	return indices;
}

template <typename T>
std::vector<int> toRank(const std::vector<T>& values) {
	const std::vector<int> indices = argsort(values);
	std::vector<int> ranks(values.size());
	for (int rank = 0; rank < indices.size(); ++rank) {
		ranks[indices[rank]] = rank;
	}
	return ranks;
}

float blxAlpha(float parent1, float parent2, float alpha, XorShift& rng) {
	float minVal = std::min(parent1, parent2);
	float maxVal = std::max(parent1, parent2);
	float range = maxVal - minVal;
	float lowerBound = minVal - range * alpha;
	float upperBound = maxVal + range * alpha;
	return rng.nextFloat(lowerBound, upperBound);
}

void saveGeneToFile(const std::vector<float>& gene,
					const std::string& filename) {
	const std::vector<int>& ranks = toRank(gene);
	std::ofstream outFile(filename);
	if (outFile.is_open()) {
		for (int i = 0; i < ranks.size(); i++) {
			outFile << ranks[i] << (i % 8 == 7 ? "\n" : ",");
		}
		outFile.close();
	} else {
		std::cerr << "Unable to open file " << filename << " for writing."
				  << std::endl;
	}
}

int main() {
	const int populationSize = 64;
	const int genomeSize = 64;
	const int eliteCount = 6;
	const int tournamentSize = 4;
	const int mutationCount = populationSize - eliteCount;
	const float mutationRate = 0.005f;
	const float blxAlphaValue = 0.5f;
	const int generations = 10000;
	const int finalEvaluationRange = 500;
	XorShift rng;
	std::vector<std::vector<float>> genes(populationSize,
										  std::vector<float>(genomeSize));
	std::vector<std::vector<float>> finalEvaluationRangeGenes;
	for (int i = 0; i < populationSize; ++i) {
		for (int j = 0; j < genomeSize; ++j) {
			genes[i][j] = rng.nextFloat();
		}
	}

	for (int gen = 0; gen < generations; ++gen) {
		std::vector<int> fitnessScores(populationSize, 0);
		for (int i = 1; i < populationSize; ++i) {
			std::swap(genes[i], genes[rng.next(i)]);
		}
		for (int i = 0; i < populationSize; ++i) {
			for (int j = 0; j < populationSize; ++j) {
				if (i == j) continue;
				StaticReversiAI ai1(toRank(genes[i]));
				StaticReversiAI ai2(toRank(genes[j]));
				// ai1: black, ai2: white
				int blackResult = 0;
				int whiteResult = 0;
				game(ai1, ai2, blackResult, whiteResult);
				fitnessScores[i] += blackResult;
				fitnessScores[j] += whiteResult;
				if (blackResult > whiteResult) {
					fitnessScores[i] += 1000;
				} else if (whiteResult > blackResult) {
					fitnessScores[j] += 1000;
				} else {
					fitnessScores[i] += 500;
					fitnessScores[j] += 500;
				}
			}
		}

		for (auto& score : fitnessScores) {
			score = -score;
		}

		const std::vector<int> sortedIndices = argsort(fitnessScores);
		std::vector<std::vector<float>> newGenes(
			populationSize, std::vector<float>(genomeSize));
		for (int i = 0; i < eliteCount; ++i) {
			newGenes[i] = genes[sortedIndices[populationSize - 1 - i]];
		}
		for (int i = eliteCount; i < populationSize; ++i) {
			int parent1Idx, parent2Idx;
			parent1Idx = sortedIndices[0];
			parent2Idx = sortedIndices[0];
			for (int j = 0; j < tournamentSize; ++j) {
				int candidateIdx = rng.next(populationSize);
				if (fitnessScores[candidateIdx] > fitnessScores[parent1Idx]) {
					parent1Idx = candidateIdx;
				}
				candidateIdx = rng.next(populationSize);
				if (fitnessScores[candidateIdx] > fitnessScores[parent2Idx]) {
					parent2Idx = candidateIdx;
				}
			}
			for (int j = 0; j < 64; ++j) {
				float childGene = std::max(
					std::min(blxAlpha(genes[parent1Idx][j],
									  genes[parent2Idx][j], blxAlphaValue, rng),
							 1.0f),
					0.0f);
				if (rng.nextFloat() < mutationRate) {
					childGene = rng.nextFloat();
				}
				newGenes[i][j] = childGene;
			}
		}
		genes = newGenes;
		if (gen >= generations - finalEvaluationRange) {
			finalEvaluationRangeGenes.push_back(newGenes[0]);
		}
		if ((gen + 1) % 10 == 0) {
			std::cout << "Generation " << (gen + 1) << std::endl;
		}
	}
	std::sort(finalEvaluationRangeGenes.begin(),
			  finalEvaluationRangeGenes.end());
	finalEvaluationRangeGenes.erase(
		std::unique(finalEvaluationRangeGenes.begin(),
					finalEvaluationRangeGenes.end()),
		finalEvaluationRangeGenes.end());
	std::vector<float> fitnessScores(finalEvaluationRangeGenes.size(), 0.0f);
	for (int i = 0; i < finalEvaluationRangeGenes.size(); ++i) {
		for (int j = 0; j < finalEvaluationRangeGenes.size(); ++j) {
			if (i == j) continue;
			StaticReversiAI ai1(toRank(finalEvaluationRangeGenes[i]));
			StaticReversiAI ai2(toRank(finalEvaluationRangeGenes[j]));
			// ai1: black, ai2: white
			int blackResult = 0;
			int whiteResult = 0;
			game(ai1, ai2, blackResult, whiteResult);
			fitnessScores[i] += blackResult;
			fitnessScores[j] += whiteResult;
			if (blackResult > whiteResult) {
				fitnessScores[i] += 1000;
			} else if (whiteResult > blackResult) {
				fitnessScores[j] += 1000;
			} else {
				fitnessScores[i] += 500;
				fitnessScores[j] += 500;
			}
		}
	}

	for (auto& score : fitnessScores) {
		score = -score;
	}

	const std::vector<int> finalSortedIndices = argsort(fitnessScores);
	const std::vector<float>& bestGene =
		finalEvaluationRangeGenes[finalSortedIndices.back()];
	saveGeneToFile(bestGene, "best_gene_reverse.csv");

	return 0;
}
