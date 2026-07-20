







// CollisionMeshObjectTree.cpp: implementation of the CCollisionMeshObjectTree class.
//
//////////////////////////////////////////////////////////////////////

#include "CollisionMeshObjectTree.h"
#include "CollisionStaticModel.h"
#include "global.h"
#include	"../4DyuchiGRX_myself97/myself97common.h"
#include	"../4DyuchiGRX_myself97/CheckClock.h"
#include	"../4DyuchiGRX_myself97/CollisionTest/CollisionTestMovingEllipsoidMeetTriangle.h"





/*
struct	BSP_BUILD_INFO1
{
	// phase1
	DWORD						dwTriCount;
	DWORD						dwCurrentCount;
	VECTOR3**					ppTriBuff;					// 三角形的指针缓冲区。
	PLANE**						ppPlaneBuff;				// 平面的指针缓冲区。
	CCollisionMeshObject**		ppObjPointer;
};
BSP_BUILD_INFO1		gBuildInfo;

struct	BSP_BUILD_INFO2
{
	DWORD						dwPlaneCount;
	PLANE**						ppResultPlane;				// 收集平面的缓冲区。
	DWORD*						pPlaneReffCount;			// 该索引的平面被引用了多少次？
	DWORD*						pResultPlaneIndex;			// 该三角形的平面索引。
};
BSP_BUILD_INFO2		gPhase2;
*/


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CCollisionMeshObjectTree::CCollisionMeshObjectTree()
{
	m_Triangle.dwCount		=	0;
	m_Triangle.ppBuff		=	0;
	m_Triangle.pdwPlaneIndex	=	0;
	m_Triangle.pBox			=	0;

	m_Plane.pPlane			=	0;
	m_Plane.dwCount			=	0;

	m_dwMemoryUsage			=	0;

	m_pOutputBuffer			=	0;
	m_dwOutputBufferCount	=	0;
//	m_pOutputLink			=	0;
	

	memset( &m_Grid, 0, sizeof(m_Grid));
}

CCollisionMeshObjectTree::~CCollisionMeshObjectTree()
{
	// 内存泄漏检查。
	if( m_Triangle.dwCount != 0)
		_asm int 3;
	if( m_Triangle.ppBuff != 0)
		_asm int 3;
	if( m_Triangle.pdwPlaneIndex != 0)
		_asm int 3;

	if( m_Plane.dwCount != 0)
		_asm int 3;
	if( m_Plane.pPlane != 0)
		_asm int 3;

}



BOOL CCollisionMeshObjectTree::CreateTree(CCollisionMeshObject *pObjBuff, DWORD dwObjCount)
{
	PrintfDebugString("CCollisionMeshObjectTree::CreateTree() ObjCount = %d\n", dwObjCount);
//	PrintfDebugCodeLine();
	DWORD	dwFuncClock	=	GetTickCount();
	
	DWORD	i, j;

	DWORD	dwTriPhaseClock	=	GetTickCount();

	// 翻查对象获取三角形数量。
	CCollisionMeshObject*	pObj	=	0;
	m_Triangle.dwCount	=	0;
	for( i = 0;i < dwObjCount; i++)
	{
		pObj	=	&(pObjBuff[i]);
		m_Triangle.dwCount	+=	pObj->GetFaceCount();
	}



	// 遍历获取三角形和平面。
	m_Triangle.ppBuff			=	new	VECTOR3*[m_Triangle.dwCount];		// 三角形缓冲区。
	m_Triangle.pdwPlaneIndex	=	new	DWORD[m_Triangle.dwCount];			// 三角形的平面索引。
	m_Triangle.ppObjBuff		=	new	CCollisionMeshObject*[m_Triangle.dwCount];		// 对象缓冲区。
	m_Triangle.pBox				=	new	MAABB[m_Triangle.dwCount];


	m_Plane.pPlane				=	new	PLANE[m_Triangle.dwCount];			// 用作存放平面的临时缓冲区..
#ifdef	_DEBUG
	// 以防万一的memset。
	memset( m_Triangle.ppBuff, 0, sizeof(VECTOR3*)*m_Triangle.dwCount);
	memset( m_Triangle.pdwPlaneIndex, 0, sizeof(DWORD)*m_Triangle.dwCount);
	memset( m_Triangle.ppObjBuff, 0, sizeof(CCollisionMeshObject*)*m_Triangle.dwCount);
	memset( m_Plane.pPlane, 0, sizeof(PLANE)*m_Triangle.dwCount);
#endif

	DWORD	dwTemp	=	0;
	for( i = 0; i < dwObjCount; i++)
	{
		pObj	=	&(pObjBuff[i]);
		DWORD			dwObjTriCount	=	pObj->GetFaceCount();
		VECTOR3*		pObjTriBuff		=	pObj->GetTriBuffer();
		for( j = 0; j < dwObjTriCount; j++)
		{
			// 三角形赋值。
			m_Triangle.ppBuff[dwTemp]	=	&(pObjTriBuff[j*3]);			// 三角形缓冲区。
			// 对象赋值
			m_Triangle.ppObjBuff[dwTemp]	=	&(pObjBuff[i]);
			// 创建平面并放入。

			// 为了减少加载时间，直接从mesh获取...当然如果是旧的地图数据则需要重新导出...-yuchi
//			m_Plane.ppPlane[dwTemp]		=	&(pObjPlane[j]);				// 平面缓冲区。
//			MakePLANE( &(m_Plane.pPlane[dwTemp]), m_Triangle.ppBuff[dwTemp], m_Triangle.ppBuff[dwTemp]+1, m_Triangle.ppBuff[dwTemp]+2);
			CalcPlaneEquation( &(m_Plane.pPlane[dwTemp]), m_Triangle.ppBuff[dwTemp]);
			
			float	fTemp	=	VECTOR3Length( &(m_Plane.pPlane[dwTemp].v3Up));
			if( fTemp <= 0.9999f)
				_asm int 3;
			if( fTemp > 1.1f)
				_asm int 3;
			// 创建MAABB并放入。
			BOOL	bMakeAABB	=	MakeAABBFromTri( &(m_Triangle.pBox[dwTemp]), m_Triangle.ppBuff[dwTemp]);
			if( bMakeAABB == FALSE)
			{
				// 进入了没有体积的三角形。
				PrintfDebugString( "CCollisionMeshObjectTree::CreateTree() 부피가 없는 삼각형이 .col 파일에 섞여있다. (The Triangle has no Volume!)\n");
				_asm int 3;
			}

			
			dwTemp++;
		}
	}

#ifdef	_DEBUG
	if( dwTemp != m_Triangle.dwCount)
		_asm int 3;
#endif
	dwTriPhaseClock	=	GetTickCount()	-	dwTriPhaseClock;
	PrintfDebugString("CCollisionMeshObjectTree::CreateTree() Tri Phase Tick = %d\n", dwTriPhaseClock);
	PrintfDebugString("CCollisionMeshObjectTree::CreateTree() TriCount = %d\n", m_Triangle.dwCount);




	// 遍历平面，筛选出相同的平面。
	PLANE*		pPlane	=	new	PLANE[m_Triangle.dwCount];			// 目标缓冲区。
#ifdef	_DEBUG
	memset( pPlane, 0, sizeof(PLANE)*m_Triangle.dwCount);
#endif
	// 如果三角形数量为一个或没有，
	if( m_Triangle.dwCount < 2)
		_asm int 3;



	DWORD	dwFindSamePlaneClock	=	GetTickCount();



	// 先把一个当作相同的，
	pPlane[0]	=	m_Plane.pPlane[0];
	m_Triangle.pdwPlaneIndex[0]	=	0;
	dwTemp		=	1;

	// 遍历三角形整个平面，
	for( i = 1; i < m_Triangle.dwCount; i++)
	{
		PLANE*		pSrc	=	&(m_Plane.pPlane[i]);
		// 遍历目标缓冲区的平面，寻找相同的。
		for( j = 0; j < dwTemp; j++)		
		{
			PLANE*		pDest	=	&(pPlane[j]);

			// 先 D
			float	fDist	=	pSrc->D		-	pDest->D;
			if( fDist > -0.01f && fDist < 0.01f)
			{
				// 法线向量。
				float	fDot	=	DotProduct( &(pDest->v3Up), &(pSrc->v3Up));
				if( fDot > 1.000001f)
					_asm int 3;
				if( fDot > 0.99f)
				{
					// 这个就是相同的。
					m_Triangle.pdwPlaneIndex[i]	=	j;
					break;		// 跳出循环。
				}
			}
				_asm nop
		}

		// 如果没找到，
		if( j == dwTemp)
		{
			pPlane[dwTemp]	=	*pSrc;					// 向缓冲区复制一个，
			m_Triangle.pdwPlaneIndex[i]	=	dwTemp;		// 将索引指向新平面，
			dwTemp++;									// 目标平面增加一个。
		}
	}

//	dwTemp;// 新平面的数量。


	// 平面缓冲区整理。
	m_Plane.dwCount		=	dwTemp;
	delete[]	m_Plane.pPlane;
	m_Plane.pPlane		=	new	PLANE[dwTemp];

	m_dwMemoryUsage	+=	sizeof(DWORD)*1;
	m_dwMemoryUsage	+=	sizeof(PLANE)*m_Plane.dwCount;


	memcpy( m_Plane.pPlane, pPlane, sizeof(PLANE)*dwTemp);

	delete[]	pPlane;
	pPlane	=	0;

	// ok
	dwFindSamePlaneClock	=	GetTickCount()	-	dwFindSamePlaneClock;
	PrintfDebugString("CCollisionMeshObjectTree::CreateTree() Plane Phase Ticks = %d\n", dwFindSamePlaneClock);





	// 创建网格。
	CreateGrid();

	// 输出缓冲区。
	CreateFindBuffer( 1);			// 此时2只是测试值。

	// 内存使用量。
	// 三角形。
	m_dwMemoryUsage	+=	sizeof(DWORD)*m_Triangle.dwCount;
	m_dwMemoryUsage	+=	sizeof(VECTOR3*)*m_Triangle.dwCount;
	m_dwMemoryUsage	+=	sizeof(CCollisionMeshObject*)*m_Triangle.dwCount;
	m_dwMemoryUsage	+=	sizeof(MAABB)*m_Triangle.dwCount;

	// 网格。
	m_dwMemoryUsage	+=	sizeof(M_GRID_SECTOR)*m_Grid.dwGridXCount*m_Grid.dwGridYCount*m_Grid.dwGridZCount;
	m_dwMemoryUsage	+=	sizeof(DWORD)*m_Grid.dwTriIndexCount;

	// 输出缓冲区。
	m_dwMemoryUsage	+=	sizeof(DWORD)*m_Triangle.dwCount;
	// 输出链接。
	m_dwMemoryUsage	+=	(sizeof(OUTPUT_LINK)*m_Triangle.dwCount+1);

	dwFuncClock	=	GetTickCount()	-	dwFuncClock;
	PrintfDebugString("CCollisionMeshObjectTree::CreateTree() Total Build Tree Ticks = %d, MemoryUsage = %d\n", dwFuncClock, m_dwMemoryUsage);
	return	TRUE;
}


void CCollisionMeshObjectTree::DeleteTree()
{
	// 删除输出缓冲区。
	DeleteFindBuffer();

	// 删除网格。
	DeleteGrid();

	// 删除三角形。
	if(m_Plane.dwCount)
	{
		delete[]	m_Plane.pPlane;
		m_Plane.pPlane		=	0;
		m_Plane.dwCount		=	0;
	}
	if( m_Triangle.dwCount)
	{
		delete[]	m_Triangle.pdwPlaneIndex;
		m_Triangle.pdwPlaneIndex	=	0;
		delete[]	m_Triangle.ppBuff;
		m_Triangle.ppBuff			=	0;
		delete[]	m_Triangle.ppObjBuff;
		m_Triangle.ppObjBuff		=	0;
		delete[]	m_Triangle.pBox;
		m_Triangle.pBox				=	0;
		m_Triangle.dwCount			=	0;
	}

	
}

void CCollisionMeshObjectTree::CreateGrid()
{
	DWORD	i, j, k;
	DWORD	a, b, c;
	M_GRID_SECTOR*	pGrid;
	// 1. 假设整个世界下方放置bsp来划分的情况？
	// 世界应该划分到什么程度？
	// 标准？世界大小？三角形数量？用什么？
	// 用世界大小比较好。
	// 负载轻的地方就轻，重的地方就重。数量多又怎样。

	// 2. 仅用网格本身持有三角形的情况。虽然差不多，但也兼做测试，切得更细一些，
	// 用很少数量的三角形来构建树。

	//下面是临时间距。实际间距会重新计算，期望间距或网格数量将从外部输入。
	VECTOR3		vGridStep;
	vGridStep.x					=	100.0f;
	vGridStep.y					=	100.0f;
	vGridStep.z					=	100.0f;

	// 先求世界包围盒。
	MAABB	Box;
	Box.Min	=	Box.Max	=	*(m_Triangle.ppBuff[0]);
	for( i = 0; i < m_Triangle.dwCount; i++)
	{
		VECTOR3*		pTriangle	=	m_Triangle.ppBuff[i];
		for( j = 0; j < 3; j++)
		{
			VECTOR3*	pV	=	pTriangle+j;		// 指针加法。注意。
			if( Box.Max.x < pV->x)
					Box.Max.x = pV->x;
			if( Box.Max.y < pV->y)
					Box.Max.y = pV->y;
			if( Box.Max.z < pV->z)
					Box.Max.z = pV->z;

			if( Box.Min.x > pV->x)
					Box.Min.x = pV->x;
			if( Box.Min.y > pV->y)
					Box.Min.y = pV->y;
			if( Box.Min.z > pV->z)
					Box.Min.z = pV->z;
		}
	}

	// +10.0f左右的边距...	 需要与否等稳定后再试着去掉并判断。
	Box.Max.x	+=	10.0f;
	Box.Max.y	+=	10.0f;
	Box.Max.z	+=	10.0f;
	Box.Min.x	-=	10.0f;
	Box.Min.y	-=	10.0f;
	Box.Min.z	-=	10.0f;

	m_Grid.WorldBox	=	Box;

	// 求网格数量，
	m_Grid.dwGridXCount	=	DWORD((Box.Max.x - Box.Min.x)	/	vGridStep.x);
	if( m_Grid.dwGridXCount == 0)
			m_Grid.dwGridXCount		=	1;			// 至少要有一个....
	m_Grid.fGridXStep	=	(Box.Max.x	-	Box.Min.x)	/	m_Grid.dwGridXCount;		// 间距重新计算。

	m_Grid.dwGridYCount	=	DWORD((Box.Max.y - Box.Min.y)	/	vGridStep.y);
	if( m_Grid.dwGridYCount == 0)
			m_Grid.dwGridYCount		=	1;			// 至少要有一个....
	m_Grid.fGridYStep	=	(Box.Max.y	-	Box.Min.y)	/	m_Grid.dwGridYCount;		// 间距重新计算。

	m_Grid.dwGridZCount	=	DWORD((Box.Max.z - Box.Min.z)	/	vGridStep.z);
	if( m_Grid.dwGridZCount == 0)
			m_Grid.dwGridZCount		=	1;			// 至少要有一个....
	m_Grid.fGridZStep	=	(Box.Max.z	-	Box.Min.z)	/	m_Grid.dwGridZCount;		// 间距重新计算。

	// 创建各网格，填充内部结构。bsp稍后处理。
	DWORD	dwGridCount	=	m_Grid.dwGridXCount * m_Grid.dwGridYCount * m_Grid.dwGridZCount;
//	m_Grid.

	m_Grid.pGrid		=	new	M_GRID_SECTOR[dwGridCount];


	memset( m_Grid.pGrid, 0, sizeof(M_GRID_SECTOR)*dwGridCount);

	// 遍历网格填充AABB。
	for( k = 0; k < m_Grid.dwGridZCount; k++)
	{
		for( j = 0; j < m_Grid.dwGridYCount; j++)
		{
			for( i = 0; i < m_Grid.dwGridXCount; i++)
			{
				_asm nop;
				// 首先创建该网格的AABB包围盒。
				pGrid		=	m_Grid.GetSector( i, j, k);
				Box.Min.x	=	m_Grid.WorldBox.Min.x + ((m_Grid.WorldBox.Max.x - m_Grid.WorldBox.Min.x) / m_Grid.dwGridXCount) * i;
				Box.Max.x	=	m_Grid.WorldBox.Min.x + ((m_Grid.WorldBox.Max.x - m_Grid.WorldBox.Min.x) / m_Grid.dwGridXCount) * (i+1);

				Box.Min.y	=	m_Grid.WorldBox.Min.y + ((m_Grid.WorldBox.Max.y - m_Grid.WorldBox.Min.y) / m_Grid.dwGridYCount) * j;
				Box.Max.y	=	m_Grid.WorldBox.Min.y + ((m_Grid.WorldBox.Max.y - m_Grid.WorldBox.Min.y) / m_Grid.dwGridYCount) * (j+1);

				Box.Min.z	=	m_Grid.WorldBox.Min.z + ((m_Grid.WorldBox.Max.z - m_Grid.WorldBox.Min.z) / m_Grid.dwGridZCount) * k;
				Box.Max.z	=	m_Grid.WorldBox.Min.z + ((m_Grid.WorldBox.Max.z - m_Grid.WorldBox.Min.z) / m_Grid.dwGridZCount) * (k+1);

				pGrid->BB	=	Box;
			}
		}
	}



	////////////////////////////////////////////////////////////////
	// 将三角形放入网格中。
	////////////////////////////////////////////////////////////////

	DWORD	dwIntegratedBuffSize	=	0;
	for( i = 0; i < m_Triangle.dwCount; i++)			// 遍历三角形，
	{
		VECTOR3*		pTri	=	m_Triangle.ppBuff[i];
		MAABB*			pBox	=	&(m_Triangle.pBox[i]);
		PLANE*			pPlane	=	&(m_Plane.pPlane[m_Triangle.pdwPlaneIndex[i]]);
		// 求该三角形所属的网格。
		DWORD	dwXStart	=	DWORD((pBox->Min.x - m_Grid.WorldBox.Min.x) / m_Grid.fGridXStep);
		DWORD	dwXEnd		=	DWORD((pBox->Max.x - m_Grid.WorldBox.Min.x) / m_Grid.fGridXStep);

		DWORD	dwYStart	=	DWORD((pBox->Min.y - m_Grid.WorldBox.Min.y) / m_Grid.fGridYStep);
		DWORD	dwYEnd		=	DWORD((pBox->Max.y - m_Grid.WorldBox.Min.y) / m_Grid.fGridYStep);

		DWORD	dwZStart	=	DWORD((pBox->Min.z - m_Grid.WorldBox.Min.z) / m_Grid.fGridZStep);
		DWORD	dwZEnd		=	DWORD((pBox->Max.z - m_Grid.WorldBox.Min.z) / m_Grid.fGridZStep);

#ifdef	_DEBUG
	// 三角形比世界包围盒更远的情况。以三角形为基准创建世界包围盒，不可能有超出世界包围盒的三角形。
	if( dwXStart > m_Grid.dwGridXCount || dwXEnd > m_Grid.dwGridXCount)
		_asm int 3;
	if( dwYStart > m_Grid.dwGridYCount || dwYEnd > m_Grid.dwGridYCount)
		_asm int 3;
	if( dwZStart > m_Grid.dwGridZCount || dwZEnd > m_Grid.dwGridZCount)
		_asm int 3;
#endif

		// 已得到起点和终点，将三角形放入对应网格。



		for( c = dwZStart; c <= dwZEnd; c++)
		{
			for( b = dwYStart; b <= dwYEnd; b++)
			{
				for( a = dwXStart; a <= dwXEnd; a++)
				{
					// 在创建整个网格共用的单一缓冲区前，计算所需量。

					_asm nop;
					pGrid	=	m_Grid.GetSector(a, b, c);
					// 该网格真的包含三角形吗？
					// 放入前测试。
					BOOL	bGridMeetTri	=	TestPlaneWithGrid( pGrid, pPlane);
					if( bGridMeetTri)
					{
						// 先在构建时临时把链表塞进dwTriStartIndex， 
						// 添加三角形索引链接。
						M_TRIANGLE_LINK*		pLink	=	new	M_TRIANGLE_LINK;
						pLink->dwIndex		=	i;
						if( pGrid->pLink)
						{
							pLink->pNext	=	pGrid->pLink;			// 插入到中间。
							pGrid->pLink	=	pLink;
						}
						else	// pGrid->pLink == 0;
						{
							pGrid->pLink			=	pLink;
							pGrid->pLink->pNext		=	0;
						}


						pGrid->dwTriCount++;
						dwIntegratedBuffSize++;
					}
					else
						_asm nop;

				}
			}
		}
		_asm nop;
	}

	dwIntegratedBuffSize;

	DWORD*		pTriIndexBuffer	=	new	DWORD[dwIntegratedBuffSize];
	DWORD		dwTriBuffUsage	=	0;


	for( c = 0; c < m_Grid.dwGridZCount; c++)
	{
		for( b = 0; b < m_Grid.dwGridYCount; b++)
		{
			for( a = 0; a < m_Grid.dwGridXCount; a++)
			{
				pGrid	=	m_Grid.GetSector(a, b, c);

//				if( pGrid->bCheck)
//					_asm int 3;
//				pGrid->bCheck	=	TRUE;
				// 遍历链表，将索引放入缓冲区。
				if( pGrid->dwTriCount)		// 如果至少有一个三角形，
				{
					DWORD	dwStartIndex	=	dwTriBuffUsage;	// pGrid->dwStart   如果直接放这里，共用体pLink会被破坏。
					M_TRIANGLE_LINK*		pLink	=	pGrid->pLink;
					M_TRIANGLE_LINK*		pNext;
					while( pLink)
					{
						pNext	=	pLink->pNext;		// 为了删除做准备...
						pTriIndexBuffer[dwTriBuffUsage]	=	pLink->dwIndex;
						dwTriBuffUsage++;
						delete	pLink;
						pLink	=	pNext;
					}
//					if( pGrid->pLink)
//						_asm int 3;
					pGrid->pLink		=	0;

					pGrid->dwTriStartIndex	=	dwStartIndex;			// 在全局缓冲区中的起始地址。
				}
				else						// 一个都没有就直接跳过吧？
				{
					pGrid->dwTriStartIndex	=	0xffffffff;		// 当然没有。
					if( pGrid->dwTriCount != 0)
						_asm int 3;
				}
				
				_asm nop;
			}
		}
	}
	_asm nop;
	m_Grid.pTriIndexBuffer		=	pTriIndexBuffer;
	m_Grid.dwTriIndexCount		=	dwTriBuffUsage;

	// 不要忘记每往网格放入三角形后就释放链接。
	_asm nop
}

void CCollisionMeshObjectTree::DeleteGrid()
{
	if( m_Grid.pGrid)
	{
		if( m_Grid.dwTriIndexCount)
		{
			delete[]	m_Grid.pTriIndexBuffer;
			m_Grid.pTriIndexBuffer		=	0;
		}

		delete[]	m_Grid.pGrid;
		m_Grid.pGrid	=	0;
	}
	_asm nop
}

// 网格和三角形相交吗？
BOOL CCollisionMeshObjectTree::TestPlaneWithGrid(M_GRID_SECTOR *pGrid, PLANE* pPlane)
{
	VECTOR3		v[8];
	// x > 0, y > 0, z > 0
	v[0]	=	pGrid->BB.Max;
	// x > 0, y > 0, z < 0
	v[1].x	=	pGrid->BB.Max.x;
	v[1].y	=	pGrid->BB.Max.y;
	v[1].z	=	pGrid->BB.Min.z;
	// x > 0, y < 0, z > 0
	v[2].x	=	pGrid->BB.Max.x;
	v[2].y	=	pGrid->BB.Min.y;
	v[2].z	=	pGrid->BB.Max.z;
	// x > 0, y < 0, z < 0
	v[3].x	=	pGrid->BB.Max.x;
	v[3].y	=	pGrid->BB.Min.y;
	v[3].z	=	pGrid->BB.Min.z;
	// x < 0, y > 0, z > 0
	v[4].x	=	pGrid->BB.Min.x;
	v[4].y	=	pGrid->BB.Max.y;
	v[4].z	=	pGrid->BB.Max.z;
	// x < 0, y > 0, z < 0

	v[5].x	=	pGrid->BB.Min.x;
	v[5].y	=	pGrid->BB.Max.y;
	v[5].z	=	pGrid->BB.Min.z;
	// x < 0, y < 0, z > 0
	v[6].x	=	pGrid->BB.Min.x;
	v[6].y	=	pGrid->BB.Min.y;
	v[6].z	=	pGrid->BB.Max.z;
	// x < 0, y < 0, z < 0
	v[7].x	=	pGrid->BB.Min.x;
	v[7].y	=	pGrid->BB.Min.y;
	v[7].z	=	pGrid->BB.Min.z;

	DWORD	i;
	DWORD	dwPositive	=	0;		// 平面前方。
	DWORD	dwNegative	=	0;		// 平面后方。
	for( i = 0; i < 8; i++)
	{
		float	fDet	=	DotProduct( &(pPlane->v3Up), &(v[i]))	+	pPlane->D;
		if( fDet < 0.0f)
			dwNegative++;
//		else
//			dwPositive++;
	}

	if( dwNegative != 8)
		return	TRUE;

//aa


	// 先进行平面测试，
//	PLANE*	pPlane	=	m_Plane.pPlane[m_Triangle.pdwPlaneIndex[dwTriIndex]];

	return	FALSE;
}

/*
DWORD CCollisionMeshObjectTree::FindTriangleWithBS(BOUNDING_SPHERE *pBS)
{

	return	0;
}
*/

DWORD CCollisionMeshObjectTree::FindTriangleWithBC(BOUNDING_CAPSULE *pBC, BOOL bFaceFromVertex, DWORD dwOutputBufferIndex)
{
#ifdef	_DEBUG
	DBG_CheckOutputBufferIndex( dwOutputBufferIndex);
#endif
	// 起始网格和结束网格是？
	MAABB	Box;
	// x
	if( pBC->v3From.x > pBC->v3To.x)
	{
		Box.Min.x	=	pBC->v3To.x;

		Box.Max.x	=	pBC->v3From.x;
	}

	else
	{
		Box.Min.x	=	pBC->v3From.x;
		Box.Max.x	=	pBC->v3To.x;
	}
	Box.Min.x	-=	pBC->fRadius;
	Box.Max.x	+=	pBC->fRadius;
	
	// y
	if( pBC->v3From.y > pBC->v3To.y)
	{
		Box.Min.y	=	pBC->v3To.y;
		Box.Max.y	=	pBC->v3From.y;
	}
	else
	{
		Box.Min.y	=	pBC->v3From.y;
		Box.Max.y	=	pBC->v3To.y;
	}
	Box.Min.y	-=	pBC->fRadius;
	Box.Max.y	+=	pBC->fRadius;

	// z
	if( pBC->v3From.z > pBC->v3To.z)
	{
		Box.Min.z	=	pBC->v3To.z;
		Box.Max.z	=	pBC->v3From.z;
	}
	else
	{
		Box.Min.z	=	pBC->v3From.z;
		Box.Max.z	=	pBC->v3To.z;
	}
	Box.Min.z	-=	pBC->fRadius;
	Box.Max.z	+=	pBC->fRadius;
	
	// 起始、结束索引。
	int		iXStart	=	int( (Box.Min.x - m_Grid.WorldBox.Min.x) / m_Grid.fGridXStep);
	int	iXEnd		=	int( (Box.Max.x - m_Grid.WorldBox.Min.x) / m_Grid.fGridXStep);
	
	int	iYStart	=	int( (Box.Min.y - m_Grid.WorldBox.Min.y) / m_Grid.fGridYStep);
	int	iYEnd		=	int( (Box.Max.y - m_Grid.WorldBox.Min.y) / m_Grid.fGridYStep);
	
	int	iZStart	=	int( (Box.Min.z - m_Grid.WorldBox.Min.z) / m_Grid.fGridZStep);
	int	iZEnd		=	int( (Box.Max.z - m_Grid.WorldBox.Min.z) / m_Grid.fGridZStep);


	if( iXStart < 0)			// 可能出现'-'值。
			iXStart	=	0;
	if( iXEnd >= (int)m_Grid.dwGridXCount)
		iXEnd	=	m_Grid.dwGridXCount-1;
	if( iYStart < 0)			// 可能出现'-'值。
			iYStart	=	0;
	if( iYEnd >= (int)m_Grid.dwGridYCount)
		iYEnd	=	m_Grid.dwGridYCount-1;
	if( iZStart < 0)			// 可能出现'-'值。
			iZStart	=	0;
	if( iZEnd >= (int)m_Grid.dwGridZCount)
		iZEnd	=	m_Grid.dwGridZCount-1;

	


	// 清除输出链接。
	ClearOutputLink( dwOutputBufferIndex);
	OUTPUT_INDEX_BUFFER*	pBuffer		=	&(m_pOutputBuffer[dwOutputBufferIndex]);
	int	i, j, k;
	for( k = iZStart; k <= iZEnd; k++)
	{
		for( j = iYStart; j <= iYEnd; j++)
		{
			for( i = iXStart; i <= iXEnd; i++)
			{
				M_GRID_SECTOR*	pGrid	=	m_Grid.GetSector( i, j, k);
				DWORD			dwStart	=	pGrid->dwTriStartIndex;						// 起始索引。
				DWORD			dwEnd	=	pGrid->dwTriCount	+	dwStart;			// 结束索引的下一个(?)。
				// 将该网格的三角形索引输出到输出缓冲区。
				DWORD	a;
				for( a = dwStart; a < dwEnd; a++)
				{
					int			iIndex	=	m_Grid.pTriIndexBuffer[a];		// 经过两次索引跳转吧？

					// 先看平面是否与BC相交？
					PLANE*		pP	=	&(m_Plane.pPlane[m_Triangle.pdwPlaneIndex[iIndex]]);
//					int		iMeet	=	BoundingCapsuleMeetPlane( pBC, pP);
//					if( i > 0)
					{
						// 如果有face选项， 
						if( bFaceFromVertex)			// 检查平面是否朝向pBC->v3From 
						{
							float	fDet	=	DotProduct( &(pP->v3Up), &(pBC->v3From))	+	pP->D;
							if( fDet >= 0)
							{
//								int		iMeet	=	BoundingCapsuleMeetPlane( pBC, pP);
//								if( iMeet >= 0)
									AddOutputLink( iIndex, dwOutputBufferIndex);	// 输出到Output缓冲区。
//								else
									_asm nop;
							}
								
						}
						else
						{
							int		iMeet	=	BoundingCapsuleMeetPlane( pBC, pP);
							if( iMeet > 0)
								AddOutputLink( iIndex, dwOutputBufferIndex);		// 直接输出到Output缓冲区。

						}
					}


//					这里
					_asm nop;
				}

			}
		}
	}
	
	// 输出链接整理。
//	m_dwOutputIndexCount		=	0;
	pBuffer->dwOutputIndexCount		=	0;
//	DWORD	dwCurrentLink	=	m_pOutputLink[0].dwNext;			// 0号是-1。
	DWORD	dwCurrentLink	=	pBuffer->pOutputLink[0].dwNext;
	while(1)
	{
//		OUTPUT_LINK*	pCurrentLink	=	&(m_pOutputLink[dwCurrentLink]);
		OUTPUT_LINK*	pCurrentLink	=	&(pBuffer->pOutputLink[dwCurrentLink]);

		// 如果是尾节点..
		if( pCurrentLink->iIndex == INT_MAX)		
			break;

		// 如果不是尾节点则记录到缓冲区。
//		m_pdwOutputIndexBuffer[m_dwOutputIndexCount]	=	pCurrentLink->iIndex;
//		m_dwOutputIndexCount++;
		pBuffer->pdwOutputIndexBuffer[pBuffer->dwOutputIndexCount]		=	pCurrentLink->iIndex;
		pBuffer->dwOutputIndexCount++;
		dwCurrentLink	=	pCurrentLink->dwNext;
	}
	


//	return	m_dwOutputIndexCount;
	return	pBuffer->dwOutputIndexCount;
}

void CCollisionMeshObjectTree::AddOutputLink(int iIndex, DWORD dwBufferIndex)
{
#ifdef	_DEBUG
	DBG_CheckOutputBufferIndex( dwBufferIndex);
#endif
	
	DWORD		dwCurrent	=	0;			// 头节点。

#ifdef	_DEBUG
	if( iIndex < 0)
		_asm int 3;
	if( iIndex >= INT_MAX)
		_asm int 3;
#endif

	OUTPUT_INDEX_BUFFER*		pBuffer		=	&(m_pOutputBuffer[dwBufferIndex]);

	while(1)
	{
		int		iCurrentIndex	=	pBuffer->pOutputLink[dwCurrent].iIndex;
		// 如果已有的索引出现，直接结束。
		if( iCurrentIndex == iIndex)
			break;		// return?
		// 如果比当前节点小，则转到下一个节点。
		if( iCurrentIndex < iIndex)
		{
			dwCurrent	=	pBuffer->pOutputLink[dwCurrent].dwNext;
			continue;
		}
#ifdef	_DEBUG
		if( iCurrentIndex <= iIndex)
			_asm int 3;
#endif
		// 当前节点大于iIndex的情况。
		// 在前一节点和当前节点之间创建节点并插入iIndex。
		DWORD	dwNewNode	=	pBuffer->dwOutputLinkCurrent;//m_dwOutputLinkCurrent;
//		m_dwOutputLinkCurrent++;
		pBuffer->dwOutputLinkCurrent++;
//		m_pOutputLink[dwNewNode].dwNext	=	dwCurrent;
//		m_pOutputLink[dwNewNode].dwPrev	=	m_pOutputLink[dwCurrent].dwPrev;

//		m_pOutputLink[dwNewNode].iIndex	=	iIndex;
		pBuffer->pOutputLink[dwNewNode].dwNext	=	dwCurrent;
		pBuffer->pOutputLink[dwNewNode].dwPrev	=	pBuffer->pOutputLink[dwCurrent].dwPrev;
		pBuffer->pOutputLink[dwNewNode].iIndex	=	iIndex;

		DWORD	dwPrevNode	=	pBuffer->pOutputLink[dwCurrent].dwPrev;
		pBuffer->pOutputLink[dwPrevNode].dwNext	=	dwNewNode;

		pBuffer->pOutputLink[dwCurrent].dwPrev		=	dwNewNode;
		break;
	}




}

void CCollisionMeshObjectTree::ClearOutputLink( DWORD dwIndex)
{

#ifdef	_DEBUG
	DBG_CheckOutputBufferIndex( dwIndex);
#endif
	m_pOutputBuffer[dwIndex].dwOutputLinkCurrent	=	2;
//	m_dwOutputLinkCurrent	=	2;				// 分配时的索引。

//	m_pOutputLink[0].dwPrev		=	0;
//	m_pOutputLink[0].dwNext		=	1;
//	m_pOutputLink[0].iIndex		=	-1;	// 无论如何这个是最前面的。
	m_pOutputBuffer[dwIndex].pOutputLink[0].dwPrev		=	0;

	m_pOutputBuffer[dwIndex].pOutputLink[0].dwNext		=	1;
	m_pOutputBuffer[dwIndex].pOutputLink[0].iIndex		=	-1;	// 无论如何这个是最前面的。

//	m_pOutputLink[1].dwNext		=	0;
//	m_pOutputLink[1].dwPrev		=	0;
//	m_pOutputLink[1].iIndex		=	INT_MAX;		// 无论如何这个是最后面的。
	m_pOutputBuffer[dwIndex].pOutputLink[1].dwNext		=	0;
	m_pOutputBuffer[dwIndex].pOutputLink[1].dwPrev		=	0;
	m_pOutputBuffer[dwIndex].pOutputLink[1].iIndex		=	INT_MAX;		// 无论如何这个是最后面的。

	
}

BOOL CCollisionMeshObjectTree::CollisionTestLine(float *pOutT, VECTOR3 *pFrom, VECTOR3 *pTo, DWORD dwOutputBufferIndex)
{
#ifdef	_DEBUG
	DBG_CheckOutputBufferIndex( dwOutputBufferIndex);
#endif

	// 本应经过树来查找，但'临时'用循环直接查找。
	VECTOR3		vVelocity;//	=	*pTo	-	*pFrom;
	VECTOR3_SUB_VECTOR3( &vVelocity, pTo, pFrom);
#ifdef	_DEBUG
	if( *pTo == *pFrom)
	{
		PrintfDebugString( "CCollisionMeshObjectTree::CollisionTestLine() pFrom과 pTo가 같다.( pFrom and pTo are Same!)\n");
		_asm int 3;
		return	FALSE;
	}
#else
	if( *pTo == *pFrom)
		return	FALSE;


	if( vVelocity.x	!= 0.0f)
		_asm nop;
	if( vVelocity.z != 0.0f)
		_asm nop;

#endif



	// 先遍历树获取三角形列表。
	BOUNDING_CAPSULE		BC;
//	BC.fRadius	=	1.0f;
	BC.fRadius	=	0.0f;
	BC.v3From	=	*pFrom;
	BC.v3To		=	*pTo;
	

	DWORD	dwFindTreeClock	=	GetLowClock();

	DWORD	dwTriFound	=	FindTriangleWithBC(&BC, TRUE, dwOutputBufferIndex);
	if( dwTriFound == 0)		// 如果没找到就直接退出，
		return	FALSE;

	dwFindTreeClock	=	GetLowClock()	-	dwFindTreeClock;

	DWORD*	pdwFoundTri	=	this->GetResultIndex(dwOutputBufferIndex);

	float	fNearestT	=	1.1f;				// 只是比1.0大的数。
	DWORD	i;
	DWORD	dwIndex;
	for( i = 0; i < dwTriFound; i++)
	{
		dwIndex		=	pdwFoundTri[i];
		
		PLANE*	pPlane	=	&(m_Plane.pPlane[m_Triangle.pdwPlaneIndex[dwIndex]]);
		// 先判断该三角形的平面与给定线段是否相交。
		float	fDot1	=	DotProduct( pFrom, &(pPlane->v3Up))	+	pPlane->D;
//		if( fDot1 > -0.0001f && fDot1 < 0.0001f)
//			fDot1	=	0.0f;
		float	fDot2	=	DotProduct( pTo, &(pPlane->v3Up))		+	pPlane->D;
//		if( fDot2 > -0.0001f && fDot2 < 0.0001f)
//			fDot2	=	0.0f;
		if( fDot1 * fDot2 >= -0.00001f)
		{
			// 跳过。
			continue;
		}

		float	t	=	-1.0f * (DotProduct( &(pPlane->v3Up), pFrom) + pPlane->D) / (DotProduct( &(pPlane->v3Up),  &vVelocity));
#ifdef	_DEBUG
		if( t > 1.0f || t < 0.0f)
//	_asm int 3;					// 如果在这里卡住，说明fDot的结果在撒谎。
			_asm nop
#endif
		// 平面上的点。
		VECTOR3		OnPlane	=	*pFrom + vVelocity * t;

		// 相交吗？
		BOOL	bMeet	=	IsTriMeetVertex( m_Triangle.ppBuff[dwIndex], &OnPlane);
		if( bMeet)
		{
			// t检查。
			if( fNearestT > t)
			{
				fNearestT	=	t;
			}
			else
				_asm nop
		}

	}

	// 如果不相交就直接返回。
	if( fNearestT	==	1.1f)
		return	FALSE;

	// 如果相交则整理返回值并返回。
	*pOutT	=	fNearestT;

	return	TRUE;


}


BOOL CCollisionMeshObjectTree::CollisionTestAAELLIPSOID(VECTOR3 *pOut, VECTOR3 *pOutLastVelocity, BOOL *pbOutLanding, AAELLIPSOID *pEllipsoid, VECTOR3 *pTo, DWORD dwOutputBufferIndex)
{
#ifdef	_DEBUG
	DBG_CheckOutputBufferIndex( dwOutputBufferIndex);
#endif

	BOOL			bFuncResult	=	FALSE;					// 最终结果。
	*pbOutLanding			=	FALSE;

	pOutLastVelocity->x		=	0.0f;
	pOutLastVelocity->y		=	0.0f;
	pOutLastVelocity->z		=	0.0f;

	*pOut	=	*pTo;

	if( pEllipsoid->P == *pTo)
	{
		// 根本没动嘛。
		*pOut	=	*pTo;
		return	bFuncResult;
	}
	
	BOOL	bLanding	=	FALSE;		// 结果是否碰到了地面？
	
	float		fRealTime	=	0.0f;		// 实际速度向量给定的时间。
	// 例如执行帧为30帧时，碰撞处理函数每1/30秒调用一次，
	// fRealTime从1/30秒流动到下一个1/30秒。
	// 这用于追踪速度向量并返回。

	// 速度向量？
	VECTOR3		vCurrentVelocity	=	*pTo	-	pEllipsoid->P;
	// 速度。
	float		fCurrentVelocity	=	VECTOR3Length( &vCurrentVelocity);
	if( fCurrentVelocity == 0.0f)
		_asm int 3;		// 不是应该在上面被过滤掉吗？



	// 当前位置。
	AAELLIPSOID			CurrentEllipsoid	=	*pEllipsoid;
	
	VECTOR3				vPrevVelocity;
	AAELLIPSOID			PrevEllipsoid;
	
	
	
	DWORD		dwLastMeetTriIndex	=	0xffffffff;
	DWORD	dwDebugLoopCount	=	0;
	while(1)
	{
		dwDebugLoopCount++;
		if( dwDebugLoopCount > 10)
			_asm nop;
		if( dwDebugLoopCount > 20)
		{
			// 就当作停下了。
			fCurrentVelocity	=	0.0f;
			vCurrentVelocity.x	=	0.0f;
			vCurrentVelocity.y	=	0.0f;
			vCurrentVelocity.z	=	0.0f;
		}

		// 如果第二次循环CurrentEllipsoid和vCurrentVelocity仍未改变，那就是有问题。
		if( fCurrentVelocity == 0.0f)
			break;


		// 为了在下面判断结果是否改变而保存。
		vPrevVelocity		=	vCurrentVelocity;
		PrevEllipsoid		=	CurrentEllipsoid;


		// 用树抓取相关三角形，
		BOUNDING_CAPSULE		BC;
		BC.fRadius		=	CurrentEllipsoid.h;

		if( CurrentEllipsoid.h < CurrentEllipsoid.w)

			BC.fRadius		=	CurrentEllipsoid.w+1000.0f;
		BC.v3From		=	CurrentEllipsoid.P;
		BC.v3To			=	CurrentEllipsoid.P + vCurrentVelocity;//*pTo;

		// 遍历树，
		DWORD	dwFindTreeClock	=	GetLowClock();
		DWORD	dwFoundTri	=	FindTriangleWithBC(&BC, TRUE, dwOutputBufferIndex);
		if( dwFoundTri > 50)
			_asm nop;			// 三角形是不是太多了？
		dwFindTreeClock	=	GetLowClock()	-	dwFindTreeClock;

		// 遍历树后的缓冲区。
		DWORD*	pFoundTriIndex	=	this->GetResultIndex( dwOutputBufferIndex);


		// 对每个三角形进行碰撞循环。
		DWORD	i;
		COLLISION_RESULT		CurrentOut;
		CurrentOut.fMeetTime	=	1.1f;
		VECTOR3*		pTargetTri;
		PLANE*			pTargetPlane;
		float			fDotPlaneVelocity;
		for( i = 0; i < dwFoundTri; i++)
		{
			
			// 参数用的移动椭球体。要不要把这个改成椭球体+速度？
			MOVING_ELLIPSOID			TestingEllipsoid;
			TestingEllipsoid.fHeight		=	CurrentEllipsoid.h;
			TestingEllipsoid.fWidth			=	CurrentEllipsoid.w;
			TestingEllipsoid.From			=	CurrentEllipsoid.P;
			TestingEllipsoid.Velocity		=	vCurrentVelocity;

			// 目标三角形。
			pTargetTri		=	m_Triangle.ppBuff[pFoundTriIndex[i]];
			pTargetPlane	=	&(m_Plane.pPlane[m_Triangle.pdwPlaneIndex[pFoundTriIndex[i]]]);

			// 如果目标三角形的平面与速度向量平行，从一开始就跳过。
			fDotPlaneVelocity	=	DotProduct( &(pTargetPlane->v3Up), &vCurrentVelocity);
			if( fDotPlaneVelocity >= 0.0f)
//			if( fDotPlaneVelocity >= -0.001f)
			{
				goto	lb_PassTest;
			}

			// 碰撞测试。
			COLLISION_RESULT		Out;		// 结果缓冲区。
			BOOL	bFound;

			DWORD	dwCollTestClock;
			dwCollTestClock	=	GetLowClock();

			bFound	=	CollisionTestMovingEllipsoidMeetTriangle( &Out, &TestingEllipsoid, pTargetTri);
			dwCollTestClock	=	GetLowClock()	-	dwCollTestClock;

			if( bFound)
			{
				// 测试是否最近的。
				if( CurrentOut.fMeetTime > Out.fMeetTime)	
				{
					// 相交的平面与行进方向不平行吗？
					float	fMeetPlaneDotVelocity	=	DotProduct( &(Out.MeetPlane.v3Up), &(TestingEllipsoid.Velocity));
					if( fMeetPlaneDotVelocity < 0)
					{
						CurrentOut	=	Out;					// 这个是正确答案。
						dwLastMeetTriIndex		=	pFoundTriIndex[i];		// 该三角形的索引。
						bFuncResult				=	TRUE;					// 至少相交过一次。
					}
					else
					{
						_asm nop;
					}
				}
			}
lb_PassTest:
			_asm nop;

		}
		

		// 最近的t？速度整理。
		if( CurrentOut.fMeetTime != 1.1f)
		{
			if( CurrentOut.dwComponentType == 10)
				_asm nop;
			// bLanding?
			CurrentOut.MeetPlane.v3Up;
			VECTOR3		vUp;
			vUp.x	=	0.0f;
			vUp.y	=	1.0f;
			vUp.z	=	0.0f;
			float	fDotLanding	=	DotProduct( &CurrentOut.MeetPlane.v3Up, &vUp);
			if( fDotLanding > 0.6f)
				bLanding		=	TRUE;
//			else
//				bLanding		=	FALSE;

			// 用找到的平面推~
			VECTOR3		NewTo;
			BOOL		bPush;
			bPush	= PushEllipsoidFromPLANE( &NewTo, &CurrentOut,  &(CurrentEllipsoid.P), &vCurrentVelocity);
			CheckVectorArray( &NewTo, 1);
			// 新的From和To。

			CurrentEllipsoid.P		=	CurrentOut.vMeetPivot;
			vCurrentVelocity		=	NewTo	-	CurrentOut.vMeetPivot;
			fCurrentVelocity		=	VECTOR3Length( &vCurrentVelocity);

			fRealTime	=	fRealTime	+	((1.0f - fRealTime) * CurrentOut.fMeetTime);	// 时间流逝处理。

			if( fRealTime < 0.0f)
					fRealTime	=	0.0f;
			if( fRealTime > 1.0f)
					fRealTime	=	1.0f;
			if( fRealTime != 0.0f)
				_asm nop;

			_asm nop;
		}
		else
		{
			break;
		}

		// 即使判定为碰撞，如果没有改变就什么都不是吧？
		// 测试保存的内容。
		if( PrevEllipsoid.P == CurrentEllipsoid.P)
		{
			if( vPrevVelocity == vCurrentVelocity)
			{

				// 就当作停下了。
				fCurrentVelocity	=	0.0f;
				vCurrentVelocity.x	=	0.0f;
				vCurrentVelocity.y	=	0.0f;
				vCurrentVelocity.z	=	0.0f;
				_asm nop;
			}
			else
			{
				_asm nop;
			}


		}

		
		_asm nop;
	}


//lbFinishCollision:
	// 每次碰撞时决定，总之需要选择...
	// 应用一次摩擦力。
	if( bLanding)
		VECTOR3_MULEQU_FLOAT( &vCurrentVelocity, 0.9f);//m_fFrictionalForce);
	*pOut	=	CurrentEllipsoid.P + vCurrentVelocity;

	float	fTimeScale;					// 实际应用到最终向量的时间是？

	fTimeScale	=	1.0f	-	fRealTime;

	if( fRealTime < 0.0f)
		_asm nop;							// 这种情况挺头疼的吧？
	if( fRealTime == 0.0f)
		_asm nop;							// 什么都没碰到的情况。
	if( fRealTime == 1.0f)
		_asm nop;							// 应该是填满了给定时间的情况吧？
	if( fRealTime > 1.0f)
		_asm nop;							// 这是什么啊... -_-;

	VECTOR3		vRealVelocity	=	vCurrentVelocity;			// 实时的呢？
	VECTOR3_MULEQU_FLOAT( &vRealVelocity, fTimeScale);

	*pOutLastVelocity	=	vRealVelocity;

	DWORD	pdwProperty[4];
	if( bFuncResult == TRUE)
	{
		m_Triangle.ppObjBuff[dwLastMeetTriIndex]->GetProperty(pdwProperty);				// 这里。
	}
	// 测试是否碰到地面。
//	这样不行。如果碰到了就返回true...
	*pbOutLanding	=	bLanding;



	return	bFuncResult;
}

DWORD*	CCollisionMeshObjectTree::GetResultIndex(DWORD dwOutputBufferIndex)
{
#ifdef	_DEBUG
	DBG_CheckOutputBufferIndex( dwOutputBufferIndex);
#endif
	return	m_pOutputBuffer[dwOutputBufferIndex].pdwOutputIndexBuffer;
}


void CCollisionMeshObjectTree::CreateFindBuffer(DWORD dwCount)
{
//	m_dwMemoryUsage	+=	sizeof(DWORD)*m_Triangle.dwCount;

	if( dwCount == 0 )
	{
		PrintfDebugString( "CCollisionMeshObjectTree::CreateFindBuffer  인자가 0이다.\n");
		_asm int 3;
		dwCount = 1;
	}

	
	m_dwOutputBufferCount		=	dwCount;
	m_pOutputBuffer				=	new	OUTPUT_INDEX_BUFFER[m_dwOutputBufferCount];
	memset( m_pOutputBuffer, 0, sizeof(OUTPUT_INDEX_BUFFER)*m_dwOutputBufferCount);
	DWORD		i;
	for( i = 0; i < m_dwOutputBufferCount; i++)
	{
		m_pOutputBuffer[i].dwOutputIndexCount		=	0;
		m_pOutputBuffer[i].pdwOutputIndexBuffer		=	new	DWORD[m_Triangle.dwCount];
		memset( m_pOutputBuffer[i].pdwOutputIndexBuffer, 0, sizeof(DWORD)*m_Triangle.dwCount);
		m_pOutputBuffer[i].pOutputLink				=	new	OUTPUT_LINK[m_Triangle.dwCount+2];			// +2是为了dummy链接。
		ClearOutputLink(i);
	}

	// 内存使用量。
	m_dwMemoryUsage	+=	sizeof(OUTPUT_INDEX_BUFFER)*m_dwOutputBufferCount;

}

void CCollisionMeshObjectTree::DeleteFindBuffer()
{
	if( m_pOutputBuffer)
	{
		DWORD	i;
		for( i = 0; i < m_dwOutputBufferCount; i++)
		{
			if(m_pOutputBuffer[i].pdwOutputIndexBuffer)
			{
				delete[]	m_pOutputBuffer[i].pdwOutputIndexBuffer;
				m_pOutputBuffer[i].pdwOutputIndexBuffer		=	0;
				m_pOutputBuffer[i].dwOutputIndexCount		=	0;
			}
			if( m_pOutputBuffer[i].pOutputLink)
			{
				delete[]	m_pOutputBuffer[i].pOutputLink;
				m_pOutputBuffer[i].pOutputLink				=	0;
				m_pOutputBuffer[i].dwOutputLinkCurrent		=	0;
			}
		}

		delete[]	m_pOutputBuffer;
		m_pOutputBuffer				=	0;
	}
}

void CCollisionMeshObjectTree::SetSimultaneousAccessCount(DWORD dwCount)
{
	if( dwCount == 0)
	{
		PrintfDebugString( "CCollisionMeshObjectTree::SetSimultaneousAccessCount	dwCount == 0 ?\n");
		_asm int 3;
		return;
	}

	if( m_dwOutputBufferCount != dwCount)
	{
		// 应该销毁重建。
		DeleteFindBuffer();
//		m_dwOutputBufferCount		=	dwCount;
		CreateFindBuffer(dwCount);
	}
	else
	{
		_asm nop
	}
}

#ifdef	_DEBUG
void CCollisionMeshObjectTree::DBG_CheckOutputBufferIndex( DWORD dwBufferIndex)
{
	if( dwBufferIndex >= m_dwOutputBufferCount)
	{
		PrintfDebugString( "CCollisionMeshObjectTree::DBG_CheckOutputBufferIndex 주어진 버퍼 인덱스 %d 는 원래 버퍼의 갯수 %d를 넘었다.\n", dwBufferIndex, m_dwOutputBufferCount);
		_asm int 3;
	}
}
#endif




