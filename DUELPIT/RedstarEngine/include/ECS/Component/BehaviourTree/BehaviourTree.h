#pragma once
#include "System/BehaviourTree/BehaviourTreeNode/BehaviourTreeNode.h"

struct BehaviourTree : IComponentData
{
	std::shared_ptr<BTNode> root;
	Blackboard blackboard;
};