//-----------------------------------------------------------------------------
// Copyright (c) 2009 Ohmtal Game Studio
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to
// deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
// IN THE SOFTWARE.
//-----------------------------------------------------------------------------
#include "basicgrid.h"
#include "cobraglobals.h"
#include "errorlog.h"
#include "tBinaryHeap.h"


#include <deque> //FIXME ? .push_front

/* Constructor */
BasicGrid::BasicGrid()
{
  
  mSquareSize = 0;
  mInitDone	  = false;
  mNodes      = nullptr;
  mDebugGrid = false;  //unused!
  mClientGame = false; //unused!

  mNodeCount = 0;
  mNodesX = 0;
  mNodesY = 0;

}

//-----------------------------------------------------------------------------

/* Destructor */
BasicGrid::~BasicGrid()
{
	mInitDone	  = false;
	SAFE_DELETE_ARRAY(mNodes);
}
//-----------------------------------------------------------------------------------------------------
/* 
TODO:
bool BasicGrid::save(const char *filename)
{

}
*/

//-----------------------------------------------------------------------------
void BasicGrid::init(RectI lArea, F32 lSquareSize)
{
	mInitDone = false;
	SAFE_DELETE_ARRAY(mNodes);
	mArea    = lArea; 
	
	mSquareSize = lSquareSize;

	mNodesX = std::ceil(mArea.len_x() / mSquareSize);
	mNodesY = std::ceil(mArea.len_y() / mSquareSize);
	mNodeCount = mNodesX * mNodesY;

	if (mNodeCount <= 0)
	{
		Log("BasicGrid: Invalid area!");
	}

	mNodes = new BasicGridNode[getNodeCount()];

	S32 i,j,n;
	BasicGridNode *lNode;
	n = 0;

	for (i=0; i<mNodesX; i++)
		for (j=0; j<mNodesY; j++)
		{

			lNode = &mNodes[i + j * mNodesX]; 
			//using top left position!
			F32 lz = 0.f;
			Point3F lPos = { mArea.getPoint().x + i * mSquareSize, mArea.getPoint().y + j * mSquareSize, 0.f };
			lNode->setPos(lPos);
			n++;

		}


    mInitDone = true;
}

//-----------------------------------------------------------------------------------------------------
S32 BasicGrid::getNodeIndex(F32 x, F32 y, bool lPrec)
{
	S32 xNode;
	S32 yNode;

	//position out of area 
	if (!mArea.pointInRect( { static_cast<S32>(x), static_cast<S32>(y) } ))
		return -1;

	if (lPrec)
	{
		//xNode = mRound(((x - mArea.getPoint().x) / mSquareSize));
		//yNode = mRound(((y - mArea.getPoint().y) / mSquareSize));
		// while this is correct in variablegrid/b2Test it sucks in ohmtal >>>no the other sucks tested it !!!
		xNode = floor(((x - mArea.getPoint().x) / mSquareSize));
		yNode = floor(((y - mArea.getPoint().y) / mSquareSize));
	} else {
		xNode = ((x - mArea.getPoint().x) / mSquareSize);
		yNode = ((y - mArea.getPoint().y) / mSquareSize);
	}
	
//old	if (xNode < 0 || xNode >= mNodesX || yNode < 0 || yNode >= mNodesY)

	if(xNode < 0 || xNode > mNodesX || yNode < 0 || yNode > mNodesY)
		return -1;

   S32 node = xNode + yNode * mNodesX;
   if(node >= 0 && node < getNodeCount())
      return node;

   return -1;
}
//-----------------------------------------------------------------------------------------------------
BasicGridNode* BasicGrid::findNode(F32 x, F32 y, S32 &nodeIndex)
{
	nodeIndex = getNodeIndex(x, y, true);
	if (nodeIndex >= 0)
		return &mNodes[nodeIndex];
	else
		return nullptr;

}

BasicGridNode* BasicGrid::findNode(F32 x, F32 y)
{
	S32 lNodeIndex = getNodeIndex(x,y, true);
	if (lNodeIndex >= 0)
		return &mNodes[lNodeIndex];
	else
		return nullptr;

}


//-----------------------------------------------------------------------------------------------------
bool BasicGrid::getNodesByRect(const RectF &lRect, std::vector<S32> &lList, bool lCanOverlap)
{
	if (!lRect.isValidRect())
		return false;

	S32 xB,yB,xE,yE;
   // upper left
	xB = ((lRect.getPoint().x - mArea.getPoint().x) / mSquareSize);
	yB = ((lRect.getPoint().y - mArea.getPoint().y) / mSquareSize);
   // bottom right
	xE = ((lRect.getPoint().x + lRect.getExtent().x - mArea.getPoint().x) / mSquareSize);
	yE = ((lRect.getPoint().y + lRect.getExtent().y - mArea.getPoint().y) / mSquareSize);

	if (lCanOverlap)
	{
		if (xB < 0)
			xB = 0;
		if (yB < 0)
			yB = 0;
		if (xE > mNodesX)
			xE = mNodesX;
			
		if  (yE > mNodesY)
			yE = mNodesY;
		

	} else {
		if (xB < 0 || yB < 0 || xE > mNodesX || yE > mNodesY)
			return false;
	}

    for (S32 i=xB; i <=xE; i++)
		for (S32 j=yB; j <=yE; j++)
		{
			S32 lNode = i + j * mNodesX;
			if (lNode < getNodeCount())
				lList.push_back(lNode);
		}

   return true;
}
//-----------------------------------------------------------------------------------------------------
 /*
 Directions:
     1  2  3
	 4  X  5
	 6  7  8
 */
BasicGridNode * BasicGrid::getNeighbour(BasicGridNode* startNode,U8 direction, S32 &nodeIndex)
{

	// BasicGridNode* BasicGrid::findNode(F32 x, F32 y)

	F32 x = startNode->getPos().x;
	F32 y = startNode->getPos().y;
	//F32 dif = mSquareSize;
	switch (direction)
	{
	    case 1:
			x -= mSquareSize;
			y -= mSquareSize;
 			break;
	    case 2:
			y -= mSquareSize;
			break;
	    case 3:
			x += mSquareSize;
			y -= mSquareSize;
			break;

	    case 4:
			x -= mSquareSize;
			break;

	    case 5:
			x += mSquareSize;
			break;

		case 6:
			x -= mSquareSize;
			y += mSquareSize;
			break;

		case 7:
			y += mSquareSize;
			break;

	    case 8:
			x += mSquareSize;
			y += mSquareSize;
			break;
	}

	return findNode(x, y, nodeIndex);

}
//-----------------------------------------------------------------------------------------------------
static S32 BINARYHEAP_COMPARE pathNodeFitnessCompare( const void* a, const void* b )
{
	// compare the fitness of a & b
	F32 aCol = ((BasicGridNode *)(a))->mFitness;
	F32 bCol = ((BasicGridNode *)(b))->mFitness;
	F32 diff = aCol - bCol;
	S32 reply = diff < 0 ? -1 : (diff > 0 ? 1 : 0);
	return reply;
}


//FIXME
// SimObject * BasicGrid::createPath(Point2F start, Point2F end, const bool smoothPath )
// {
// 	bool result = false;
// 	std::vector<BasicGridNode*> replyList;
//
// 	BasicGridNode* startNode = findNode(start.x, start.y);
// 	BasicGridNode* goalNode = findNode(end.x, end.y);
// 	if (startNode && goalNode) {
// 		result = this->generatePath(startNode, goalNode, replyList, smoothPath);
// 	}
//
//
//
// 	if (result)
// 	{
//
// 		SimObject * pathObject = new SimObject();
//
// 		F32 halfSquareSize = getSquareSize() / 2;
//
// 		for (U32 i = 0; i < replyList.size(); i++)
// 		{
// 			//SPAM!! Con::printf("Node %d : %f,%f)",i,replyList[i]->getPos().x,replyList[i]->getPos().y);
//
// 			char nbuf[64];dMemset(nbuf,0,64);
// 			dSprintf(nbuf,20,"node%d",i);
// 			const char *fieldName = StringTable->insert(nbuf);
//
// 			//XXTH 2021-04-24 changed to center and Point2I
// 			dSprintf(nbuf, 64, "%d %d",
// 				(U32)(replyList[i]->getPos().x + halfSquareSize),
// 				(U32)(replyList[i]->getPos().y + halfSquareSize)
// 			);
//
//
//
// 			//old dSprintf(nbuf,64,"%f %f %f",replyList[i]->getPos().x,replyList[i]->getPos().y,replyList[i]->getPos().z);
//
// 			pathObject->setDataField( fieldName, nullptr, nbuf );
//
// 		}
// 		return pathObject;
// 	}
// 	return nullptr;
// }


S32 BasicGrid::getPathCosts(Point2F start, Point2F end)
{
	bool result = false;
	std::deque<BasicGridNode*> replyList;

	BasicGridNode* startNode = findNode(start.x, start.y);
	BasicGridNode* goalNode = findNode(end.x, end.y);
	if (startNode && goalNode) {

		//check cache !!! 
		

		//no cache we generate
		result = this->generatePath(startNode, goalNode, replyList);
	}

	if (result)
	{
		//add to cache

		//return list size
		return replyList.size();
	}

	return -1;

}

//-----------------------------------------------------------------------------------------------------
// BasicGrid::CreateAllPairsCostsTable()
// precompile ALL possible pathes 
//-----------------------------------------------------------------------------------------------------
#ifdef BasicGridPRECOMPILE
std::vector<std::vector<U32> >BasicGrid::CreateAllPairsCostsTable()

{

	//create a two dimensional vector
	std::vector<U32> row(getNodeCount(), 0);
	std::vector<std::vector<U32> > PathCosts(getNodeCount(), row);

	Vector<BasicGridNode*> replyList;

	for (int source = 0; source < getNodeCount(); ++source)
	{

		//iterate through every node in the graph and grab the cost to travel to
		//that node
		for (int target = 0; target < getNodeCount(); ++target)
		{
			if (source != target )
			{
				if (generatePath(&mNodes[source], &mNodes[target], replyList, false))
				{
					PathCosts[source][target] = replyList.size();
				}
				else {
					PathCosts[source][target] = M_MAXS32;
				}
				
			}
		}//next target node

	}//next source node

	return PathCosts;

}
S32 BasicGrid::getNodeToNodeCosts(Point2F from, Point2F to)
{
	Con::errorf("table mPathCosts size: %d", sizeof(mPathCosts));
	S32 startNodeIdx = getNodeIndex(from.x, from.y);
	S32 endNodeIdx = getNodeIndex(to.x, to.y);
	return -1;
}
#endif
//-----------------------------------------------------------------------------------------------------
// BasicGrid::generatePath create a path between 2 nodes  Astar ?!
// need some tuning the node information are cleared after the path is generated
// so the must rebuild every time which is costy 

//-----------------------------------------------------------------------------------------------------
bool BasicGrid::generatePath(BasicGridNode* startNode, BasicGridNode* goalNode, std::deque<BasicGridNode*> &replyList, const bool smoothPath)
{
	
	//F32 lCostToGoal = 0.f;

	//ignore unwalkable or same node
	if (goalNode->getPathWeight() == 255 || startNode == goalNode)
		return false;

	// openList is a binary heap
	BinaryHeap<BasicGridNode*> openList(getNodeCount(), pathNodeFitnessCompare);

	// list of all nodes which were affected during this pathfinding
	std::vector<BasicGridNode*> affectedList;
	affectedList.clear();


	// add start node to open list
	startNode->mHeuristicCostToGoal = estimateCostToGoal(startNode, goalNode);
	startNode->mFitness = startNode->mLowestCostFromStart + startNode->mHeuristicCostToGoal;
	startNode->mOpen = true;
	openList.push(startNode);



	// keep searching while nodes in open list
	while (openList.size() > 0)
	{
		// first element is the lowest cost
		BasicGridNode* currentNode = openList.front();

		// remove the first element from the openList
		openList.pop();

		// add the current node to affected list
		affectedList.push_back(currentNode);

		// set it as closed
		currentNode->mOpen = false;
		currentNode->mClosed = true;

		// iterate over all its neighbours

  		for (U32 i = 1; i < 9; ++i)
		{
			S32 lNodeIndex;
			BasicGridNode* currentNeighbour = getNeighbour(currentNode,i, lNodeIndex);

			if (!currentNeighbour)
				continue;
			// add current neighbour to affected list
			affectedList.push_back(currentNeighbour);

			// its closed, or not walkable, ignore the neighbour
			if ( (currentNeighbour->mClosed)  || (currentNeighbour->getPathWeight() == 255) )
				continue;

			// if its not open, add it
			if (!currentNeighbour->mOpen)
			{
				// set this neighbours parent as the current node
				currentNeighbour->mParent = currentNode;

				// set the lowest cost, heuristic and fitness
				currentNeighbour->mLowestCostFromStart = currentNeighbour->mParent->mLowestCostFromStart + estimateCostToGoal(currentNeighbour, currentNeighbour->mParent);
				currentNeighbour->mHeuristicCostToGoal = estimateCostToGoal(currentNeighbour, goalNode);
				currentNeighbour->mFitness = currentNeighbour->mLowestCostFromStart + currentNeighbour->mHeuristicCostToGoal + currentNeighbour->getPathWeight();

				// set as open node
				currentNeighbour->mOpen = true;

				// add to open list
				openList.push(currentNeighbour);
			} else
			{
				// see neighbour already has the current node as its parent
				if (currentNeighbour->mParent != currentNode)
				{
					// see if this neighbour is a quicker path
					F32 costFromThisNode = currentNode->mLowestCostFromStart 
						                   + estimateCostToGoal(currentNeighbour, currentNode) + currentNeighbour->getPathWeight();
					if (currentNeighbour->mLowestCostFromStart > costFromThisNode)
					{
						// neighbour is better
						currentNeighbour->mLowestCostFromStart = costFromThisNode;
						currentNeighbour->mParent = currentNode;
					}
				}

				// close the node
				currentNeighbour->mClosed = false;
			}

			// see if we have reached the end yet
			if (currentNeighbour == goalNode)
			{
				// go back over all the nodes parents and construct the path
				BasicGridNode* currentTraceNode = goalNode;

				// keep going whilst able to find a parent
				while (currentTraceNode) {

					// add the node to the reply list

					//FIXME ? push_front is bad! replyList.push_front(currentTraceNode);
					replyList.push_front(currentTraceNode);
					//lCostToGoal += currentTraceNode->mFitness;
					// set parent as parents parent
					currentTraceNode = currentTraceNode->mParent;
				}


				// smooth the path
				if (smoothPath)
				{
//FIXME					this->smoothPath(replyList);
				}


				// reset the affected node pathfinding variables
				this->resetNodeVariables(affectedList);
				affectedList.clear();

				// found a path - return happy
				// Con::errorf("BASIC GRID TEST COSTS: %5.3f PATHLEN:%d", lCostToGoal, replyList.size());
				
				return true;
			}
		}
	}

	// reset the affected node pathfinding variables
	this->resetNodeVariables(affectedList);
	affectedList.clear();

	// couldn't find a path!
	return false;
}

void BasicGrid::resetNodeVariables(std::vector<BasicGridNode*> &affectedList)
{
	// iterate over the affected list and reset the path finding variables
	for (U32 i = 0; i < affectedList.size(); i++)
	{
		affectedList[i]->mFitness = 0.0f;
		affectedList[i]->mLowestCostFromStart = 0.0f;
		affectedList[i]->mHeuristicCostToGoal = 0.0f;
		affectedList[i]->mParent = 0;
		affectedList[i]->mOpen = false;
		affectedList[i]->mClosed = false;
	}
}

F32 BasicGrid::estimateCostToGoal(BasicGridNode* from, BasicGridNode* goal)
{
	return (goal->getPos() - from->getPos()).len();
}
