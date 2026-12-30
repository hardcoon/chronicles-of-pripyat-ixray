#include "stdafx.h"
#include "UIActorMenu.h"
#include "../Inventory.h"
#include "../InventoryOwner.h"
#include "UIInventoryUtilities.h"
#include "UIItemInfo.h"
#include "../Level.h"
#include "UICellItemFactory.h"
#include "UIDragDropListEx.h"
#include "UIDragDropReferenceList.h"
#include "UICellCustomItems.h"
#include "UIItemInfo.h"
#include "../../xrUI/Widgets/UIFrameLineWnd.h"
#include "../../xrUI/Widgets/UIPropertiesBox.h"
#include "../../xrUI/Widgets/UIListBoxItem.h"
#include "UIMainIngameWnd.h"
#include "UIGameCustom.h"
#include "eatable_item_object.h"

#include "../Silencer.h"
#include "../Scope.h"
#include "../GrenadeLauncher.h"
#include "../Artefact.h"
#include "../eatable_item.h"
#include "../BottleItem.h"
#include "../WeaponMagazined.h"
#include "../medkit.h"
#include "../antirad.h"
#include "../CustomOutfit.h"
#include "../ActorHelmet.h"
#include "../../xrUI/UICursor.h"
#include "../MPPlayersBag.h"
#include "../player_hud.h"
#include "../CustomDevice.h"
#include "../PDA.h"

#include "../actor_defs.h"
#include "../InventoryBox.h"
#include "../Car.h"
#include "../../xrUI/Widgets/UI3tButton.h"

#include "../game_sv_single.h"
#include "ai_object_location.h"

using namespace luabind; //Alundaio

namespace
{
// COP_ENGINE_PATCH: COP-ENG-232 - share the ten custom-use keys between menu rows and clicks.
struct CustomUseAction
{
	LPCSTR text_key;
	LPCSTR functor_key;
	u32 tag;
};

constexpr CustomUseAction custom_use_actions[] = {
	{"use1_text", "use1_functor", INVENTORY_EAT2_ACTION},
	{"use2_text", "use2_functor", INVENTORY_EAT3_ACTION},
	{"use3_text", "use3_functor", INVENTORY_EAT4_ACTION},
	{"use4_text", "use4_functor", INVENTORY_EAT5_ACTION},
	{"use5_text", "use5_functor", INVENTORY_EAT6_ACTION},
	{"use6_text", "use6_functor", INVENTORY_EAT7_ACTION},
	{"use7_text", "use7_functor", INVENTORY_EAT8_ACTION},
	{"use8_text", "use8_functor", INVENTORY_EAT9_ACTION},
	{"use9_text", "use9_functor", INVENTORY_EAT10_ACTION},
	{"use10_text", "use10_functor", INVENTORY_EAT11_ACTION}
};
}


void move_item_from_to(u16 from_id, u16 to_id, u16 what_id);

void CUIActorMenu::InitInventoryMode()
{
	m_pInventoryBagList->Show(true);
	m_pInventoryBeltList->Show(true);

	for (u8 i = 1; i <= m_slot_count; ++i)
	{
		if (m_pInvList[i])
			m_pInvList[i]->Show(true);
	}
	if (m_pQuickSlot)
	m_pQuickSlot->Show(true);
	m_pTrashList->Show(true);
	m_RightDelimiter->Show(false);
	if (m_clock_value)
		m_clock_value->Show(true);

	InitInventoryContents(m_pInventoryBagList);

	VERIFY(CurrentGameUI());
	CurrentGameUI()->UIMainIngameWnd->ShowZoneMap(true);
}

void CUIActorMenu::DeInitInventoryMode()
{
	m_pTrashList->Show(false);
	if (m_clock_value)
		m_clock_value->Show(false);
	clear_highlight_lists();
}

void CUIActorMenu::SendEvent_ActivateSlot(u16 slot, u16 recipient)
{
	NET_Packet						P;
	CGameObject::u_EventGen			(P, GEG_PLAYER_ACTIVATE_SLOT, recipient);
	P.w_u16							(slot);
	CGameObject::u_EventSend		(P);
	clear_highlight_lists			();
}

void CUIActorMenu::SendEvent_Item2Slot(PIItem pItem, u16 recipient, u16 slot_id)
{
	if(pItem->parent_id()!=recipient)
		move_item_from_to			(pItem->parent_id(), recipient, pItem->object_id());

	NET_Packet						P;
	CGameObject::u_EventGen			(P, GEG_PLAYER_ITEM2SLOT, pItem->object().H_Parent()->ID());
	P.w_u16							(pItem->object().ID());
	P.w_u16							(slot_id);
	CGameObject::u_EventSend		(P);
	clear_highlight_lists			();

	PlaySnd							(eItemToSlot);
};

void CUIActorMenu::SendEvent_Item2Belt(PIItem pItem, u16 recipient)
{
	if(pItem->parent_id()!=recipient)
		move_item_from_to			(pItem->parent_id(), recipient, pItem->object_id());

	NET_Packet						P;
	CGameObject::u_EventGen			(P, GEG_PLAYER_ITEM2BELT, pItem->object().H_Parent()->ID());
	P.w_u16							(pItem->object().ID());
	CGameObject::u_EventSend		(P);
	clear_highlight_lists			();

	PlaySnd							(eItemToBelt);
};

void CUIActorMenu::SendEvent_Item2Ruck(PIItem pItem, u16 recipient)
{
	if(pItem->parent_id()!=recipient)
		move_item_from_to			(pItem->parent_id(), recipient, pItem->object_id());

	NET_Packet						P;
	CGameObject::u_EventGen			(P, GEG_PLAYER_ITEM2RUCK, pItem->object().H_Parent()->ID());
	P.w_u16							(pItem->object().ID());
	CGameObject::u_EventSend		(P);
	clear_highlight_lists			();

	PlaySnd							(eItemToRuck);
};

void CUIActorMenu::SendEvent_Item_Eat(PIItem pItem, u16 recipient)
{
	if(pItem->parent_id()!=recipient)
		move_item_from_to			(pItem->parent_id(), recipient, pItem->object_id());

	NET_Packet						P;
	CGameObject::u_EventGen			(P, GEG_PLAYER_ITEM_EAT, recipient);
	P.w_u16							(pItem->object().ID());
	CGameObject::u_EventSend		(P);
	clear_highlight_lists			();
};

void CUIActorMenu::SendEvent_Item_Drop(PIItem pItem, u16 recipient)
{
	R_ASSERT(pItem->parent_id()==recipient);
	if (!IsGameTypeSingle())
		pItem->DenyTrade();
	//pItem->SetDropManual			(TRUE);
	NET_Packet					P;
	pItem->object().u_EventGen	(P,GE_OWNERSHIP_REJECT,pItem->parent_id());
	P.w_u16						(pItem->object().ID());
	pItem->object().u_EventSend	(P);
	PlaySnd						(eDropItem);
	clear_highlight_lists			();
}

void CUIActorMenu::DropAllCurrentItem()
{
	if ( CurrentIItem() && !CurrentIItem()->IsQuestItem() )
	{
		u32 const cnt = CurrentItem()->ChildsCount();
		for( u32 i = 0; i < cnt; ++i )
		{
			CUICellItem*	itm  = CurrentItem()->PopChild(nullptr);
			PIItem			iitm = (PIItem)itm->m_pData;
			SendEvent_Item_Drop( iitm, m_pActorInvOwner->object_id() );
		}

		SendEvent_Item_Drop( CurrentIItem(), m_pActorInvOwner->object_id() );
	}
	SetCurrentItem								(nullptr);
}

bool CUIActorMenu::DropAllItemsFromRuck( bool quest_force )
{
	if ( !IsShown() || !m_pInventoryBagList || m_currMenuMode != mmInventory )
	{
		return false;
	}

	u32 const ci_count = m_pInventoryBagList->ItemsCount();
	for ( u32 i = 0; i < ci_count; ++i )
	{
		CUICellItem* ci = m_pInventoryBagList->GetItemIdx( i );
		VERIFY( ci );
		PIItem item = (PIItem)ci->m_pData;
		VERIFY( item );

		if ( !quest_force && item->IsQuestItem() )
		{
			continue;
		}

		u32 const cnt = ci->ChildsCount();
		for( u32 j = 0; j < cnt; ++j )
		{
			CUICellItem*	child_ci   = ci->PopChild(nullptr);
			PIItem			child_item = (PIItem)child_ci->m_pData;
			SendEvent_Item_Drop( child_item, m_pActorInvOwner->object_id() );
		}
		SendEvent_Item_Drop( item, m_pActorInvOwner->object_id() );
	}

	SetCurrentItem( nullptr );
	return true;
}

bool FindItemInList(CUIDragDropListEx* lst, PIItem pItem, CUICellItem*& ci_res)
{
	u32 count = lst->ItemsCount();
	for (u32 i=0; i<count; ++i)
	{
		CUICellItem* ci				= lst->GetItemIdx(i);
		for(u32 j=0; j<ci->ChildsCount(); ++j)
		{
			CUIInventoryCellItem* ici = smart_cast<CUIInventoryCellItem*>(ci->Child(j));
			if(ici->object()==pItem)
			{
				ci_res = ici;
				//lst->RemoveItem(ci,false);
				return true;
			}
		}

		CUIInventoryCellItem* ici = smart_cast<CUIInventoryCellItem*>(ci);
		if(ici->object()==pItem)
		{
			ci_res = ci;
			//lst->RemoveItem(ci,false);
			return true;
		}
	}
	return false;
}

bool RemoveItemFromList(CUIDragDropListEx* lst, PIItem pItem)
{// fixme
	CUICellItem*	ci	= nullptr;
	if(FindItemInList(lst, pItem, ci))
	{
		R_ASSERT		(ci);

		CUICellItem* dying_cell = lst->RemoveItem	(ci, false);
		xr_delete(dying_cell);

		return			true;
	}else
		return			false;
}

void CUIActorMenu::OnInventoryAction(PIItem pItem, u16 action_type)
{
	// COP_ENGINE_PATCH: COP-ENG-253 - live ownership events supersede a snapshot.
	if (action_type == GE_TRADE_BUY || action_type == GE_OWNERSHIP_TAKE ||
		action_type == GE_TRADE_SELL || action_type == GE_OWNERSHIP_REJECT)
	{
		m_inventoryFill[0].Cancel(pItem->object_id());
		m_inventoryFill[1].Cancel(pItem->object_id());
	}
	CUIDragDropListEx* all_lists[] =
	{
		m_pInventoryBeltList,
		m_pInventoryBagList,
		m_pTradeActorBagList,
		m_pTradeActorList,
		nullptr
	};

	switch (action_type)
	{
		case GE_TRADE_BUY :
		case GE_OWNERSHIP_TAKE :
			{
				u32 i			= 0;
				bool b_already	= false;

				CUIDragDropListEx* lst_to_add		= nullptr;
				SInvItemPlace pl						= pItem->m_ItemCurrPlace;
				if ( pItem->BaseSlot() == GRENADE_SLOT )
				{
					pl.type		= eItemPlaceRuck;
					pl.slot_id	= GRENADE_SLOT;
				}

				if(pl.type==eItemPlaceSlot)
					lst_to_add						= GetSlotList(pl.slot_id);
				else if(pl.type==eItemPlaceBelt)
					lst_to_add						= GetListByType(iActorBelt);
				else/* if(pl.type==eItemPlaceRuck)*/
				{
					if(pItem->parent_id()==m_pActorInvOwner->object_id())
						lst_to_add						= GetListByType(iActorBag);
					else
						lst_to_add						= GetListByType(iDeadBodyBag);
				}


				while ( all_lists[i] )
				{
					CUIDragDropListEx*	curr = all_lists[i];
					CUICellItem*		ci   = nullptr;

					if ( FindItemInList(curr, pItem, ci) )
					{
						if ( lst_to_add != curr )
						{
							RemoveItemFromList(curr, pItem);
						}
						else
						{
							b_already = true;
						}
						//break;
					}
					++i;
				}
				
				for (u8 i = 1; i <= m_slot_count; ++i)
				{
					CUIDragDropListEx* curr = m_pInvList[i];
					if (curr)
					{
						CUICellItem* ci = nullptr;
						if (FindItemInList(curr, pItem, ci))
						{
							if (lst_to_add != curr)
								RemoveItemFromList(curr, pItem);
							else
								b_already = true;
						}
					}
				}

				CUICellItem* ci = nullptr;
				if(GetMenuMode()==mmDeadBodySearch && FindItemInList(m_pDeadBodyBagList, pItem, ci))
					break;

				if ( !b_already )
				{
					if ( lst_to_add )
					{
						CUICellItem* itm	= create_cell_item(pItem);
						lst_to_add->SetItem	(itm);
					}
				}
				if(m_pActorInvOwner && m_pQuickSlot)
					m_pQuickSlot->ReloadReferences(m_pActorInvOwner);
			}break;
		case GE_TRADE_SELL :
		case GE_OWNERSHIP_REJECT :
			{
				if(CUIDragDropListEx::m_drag_item)
				{
					CUIInventoryCellItem* ici = smart_cast<CUIInventoryCellItem*>(CUIDragDropListEx::m_drag_item->ParentItem());
					R_ASSERT(ici);
					if(ici->object()==pItem)
					{
						CUIDragDropListEx*	_drag_owner		= ici->OwnerList();
						_drag_owner->DestroyDragItem		();
					}
				}

				if (!IsGameTypeSingle() && pItem->parent_id() != m_pActorInvOwner->object_id())
				{
					CUIDragDropListEx* lst_to_remove = NULL;
					lst_to_remove = GetListByType(iDeadBodyBag);
					RemoveItemFromList(lst_to_remove, pItem);
				}
				else
				{
					u32 i = 0;
					while (all_lists[i])
					{
						CUIDragDropListEx* curr = all_lists[i];
						if (RemoveItemFromList(curr, pItem))
						{
							break;
						}
						++i;
					}
				}
				
				for (u8 i = 1; i <= m_slot_count; ++i)
				{
					CUIDragDropListEx* curr = m_pInvList[i];
					if (curr)
					{
						if (RemoveItemFromList(curr, pItem))
							break;
					}
				}


				if(m_pActorInvOwner && m_pQuickSlot)
					m_pQuickSlot->ReloadReferences(m_pActorInvOwner);
			}break;
	}
	UpdateItemsPlace();
	UpdateConditionProgressBars();
}
void CUIActorMenu::AttachAddon(PIItem item_to_upgrade)
{
	PlaySnd										(eAttachAddon);
	R_ASSERT									(item_to_upgrade);
	if (OnClient())
	{
		NET_Packet								P;
		CGameObject::u_EventGen					(P, GE_ADDON_ATTACH, item_to_upgrade->object().ID());
		P.w_u16									(CurrentIItem()->object().ID());
		CGameObject::u_EventSend				(P);
	};

	item_to_upgrade->Attach						(CurrentIItem(), true);

	SetCurrentItem								(nullptr);
}

void CUIActorMenu::DetachAddon(LPCSTR addon_name, PIItem itm)
{
	PlaySnd										(eDetachAddon);
	if (OnClient())
	{
		NET_Packet								P;
		if(itm==nullptr)
			CGameObject::u_EventGen				(P, GE_ADDON_DETACH, CurrentIItem()->object().ID());
		else
			CGameObject::u_EventGen				(P, GE_ADDON_DETACH, itm->object().ID());

		P.w_stringZ								(addon_name);
		CGameObject::u_EventSend				(P);
		return;
	}
	if(itm==nullptr)
		CurrentIItem()->Detach					(addon_name, true);
	else
		itm->Detach								(addon_name, true);
}

void CUIActorMenu::UnloadWeapon(CWeaponMagazined* pWpn)
{
	if (!pWpn) return;

	if (IsGameTypeSingle())
	{
		pWpn->UnloadMagazine();
	}
	else
	{
		NET_Packet	P;
		CGameObject::u_EventGen(P, GE_WPN_UNLOAD_AMMO, pWpn->ID());
		P.w_u8(0);
		CGameObject::u_EventSend(P);
	}
}

void CUIActorMenu::InitCellForSlot( u16 slot_idx )
{
	VERIFY( KNIFE_SLOT <= slot_idx && slot_idx <= LAST_SLOT );
	PIItem item	= m_pActorInvOwner->inventory().ItemFromSlot(slot_idx);
	if ( !item )
	{
		return;
	}

	CUIDragDropListEx* curr_list	= GetSlotList( slot_idx );
	CUICellItem* cell_item			= create_cell_item( item );
	curr_list->SetItem( cell_item );
	if ( m_currMenuMode == mmTrade && m_pPartnerInvOwner )
		ColorizeItem( cell_item, !CanMoveToPartner( item ) );

	//CCustomOutfit* outfit = smart_cast<CCustomOutfit*>(item);
	//if(outfit)
	//	outfit->ReloadBonesProtection();

	//CHelmet* helmet = smart_cast<CHelmet*>(item);
	//if(helmet)
	//	helmet->ReloadBonesProtection();
}

// COP_ENGINE_PATCH: COP-ENG-385 - an opt-in placement rule, independent of
// item type, icon size and the registry used by trading and the F1 catalog.
static bool PlaceLastInActorBag(PIItem item)
{
	return READ_IF_EXISTS(pSettings, r_bool, item->object().cNameSect().c_str(), "inv_sort_last", false);
}

void CUIActorMenu::InitInventoryContents(CUIDragDropListEx* pBagList)
{
	ClearAllLists				();
	m_pMouseCapturer			= nullptr;
	m_UIPropertiesBox->Hide		();
	SetCurrentItem				(nullptr);

	for (u8 i = 1; i <= m_slot_count; ++i)
	{
		if (m_pInvList[i])
			InitCellForSlot(i);
		else
		{
			if (i != BOLT_SLOT && i != PDA_SLOT && !m_pActorInvOwner->inventory().SlotIsPersistent(i))
				InitCellForSlot(i);
		}
	}


	CUIDragDropListEx* curr_list = m_pInventoryBeltList;
	TIItemContainer::iterator itb = m_pActorInvOwner->inventory().m_belt.begin();
	TIItemContainer::iterator ite = m_pActorInvOwner->inventory().m_belt.end();
	for ( ; itb != ite; ++itb )
	{
		CUICellItem* itm		= create_cell_item(*itb);
		curr_list->SetItem		(itm);
		if ( m_currMenuMode == mmTrade && m_pPartnerInvOwner )
			ColorizeItem( itm, !CanMoveToPartner( *itb ) );
	}

	TIItemContainer				ruck_list;
	ruck_list					= m_pActorInvOwner->inventory().m_ruck;
	// COP_ENGINE_PATCH: COP-ENG-253 - trade/upgrade keep their complete-list contract.
	if (BeginInventoryFill(pBagList, ruck_list))
	{
		if (m_pQuickSlot) m_pQuickSlot->ReloadReferences(m_pActorInvOwner);
		return;
	}
	std::sort					( ruck_list.begin(), ruck_list.end(), InventoryUtilities::GreaterRoomInRuck );

	// Keep the existing sort order within each part, including stacks.
	const auto notesBegin = std::stable_partition(ruck_list.begin(), ruck_list.end(),
		[](PIItem item) { return !PlaceLastInActorBag(item); });
	curr_list					= pBagList;

	itb = ruck_list.begin();
	ite = ruck_list.end();
	for ( ; itb != ite; ++itb )
	{
		CMPPlayersBag* bag = smart_cast<CMPPlayersBag*>( &(*itb)->object() );
		if ( bag )
			continue;

		CUICellItem* itm = create_cell_item( *itb );
		if (itb >= notesBegin)
			curr_list->SetItemAtEnd(itm);
		else
			curr_list->SetItem(itm);
		if ( m_currMenuMode == mmTrade && m_pPartnerInvOwner )
			ColorizeItem( itm, !CanMoveToPartner( *itb ) );

		//CCustomOutfit* outfit = smart_cast<CCustomOutfit*>(*itb);
		//if(outfit)
		//	outfit->ReloadBonesProtection();

		//CHelmet* helmet = smart_cast<CHelmet*>(*itb);
		//if(helmet)
		//	helmet->ReloadBonesProtection();
	}
	if (m_pQuickSlot)
	m_pQuickSlot->ReloadReferences(m_pActorInvOwner);
}

// COP_ENGINE_PATCH: COP-ENG-253 - bounded work at the end of the UI frame.
bool CUIActorMenu::IsInventoryFillPending(CUIDragDropListEx* list) const
{
	if (list == m_pInventoryBagList) return m_inventoryFill[0].Busy();
	if (list == m_pDeadBodyBagList) return m_inventoryFill[1].Busy();
	return false;
}

bool CUIActorMenu::BeginInventoryFill(CUIDragDropListEx* list, const TIItemContainer& items)
{
	if (!IsGameTypeSingle() || (m_currMenuMode != mmInventory && m_currMenuMode != mmDeadBodySearch) || items.size() < 64)
		return false;
	const u32 index = list == m_pInventoryBagList ? 0 : 1;
	if (index == 1 && (list != m_pDeadBodyBagList || m_currMenuMode != mmDeadBodySearch)) return false;
	auto& queue = m_inventoryFill[index];
	queue.Clear();
	for (PIItem item : items)
	{
		if (index == 0 && smart_cast<CMPPlayersBag*>(&item->object())) continue;
		queue.Add(item->object_id());
	}
	UpdateInventoryFillButtons();
	return true;
}

PIItem CUIActorMenu::ResolveInventoryFillItem(u32 index, u16 id) const
{
	CObject* object = Level().Objects.net_Find(id);
	if (!object || object->getDestroy()) return nullptr;
	PIItem item = object->cast_inventory_item();
	if (!item || !m_pActorInvOwner) return nullptr;
	if (index == 0)
		return item->parent_id() == m_pActorInvOwner->object_id() &&
			item->m_ItemCurrPlace.type == eItemPlaceRuck ? item : nullptr;
	const u16 owner = m_pInvBox ? m_pInvBox->ID() : (m_pPartnerInvOwner ? m_pPartnerInvOwner->object_id() : u16(-1));
	return m_currMenuMode == mmDeadBodySearch && item->parent_id() == owner ? item : nullptr;
}

void CUIActorMenu::CancelInventoryFill()
{
	m_inventoryFill[0].Clear();
	m_inventoryFill[1].Clear();
	m_inventoryFillTurn = 0;
	UpdateInventoryFillButtons();
}

void CUIActorMenu::UpdateInventoryFillButtons()
{
	if (m_takeall_button) m_takeall_button->Enable(!m_inventoryFill[1].Busy());
	if (m_putall_button) m_putall_button->Enable(!m_inventoryFill[0].Busy() && !m_inventoryFill[1].Busy());
}

void CUIActorMenu::UpdateInventoryFill()
{
	if (!m_inventoryFill[0].Busy() && !m_inventoryFill[1].Busy()) return;
	if (!IsShown() || (m_currMenuMode != mmInventory && m_currMenuMode != mmDeadBodySearch))
	{
		CancelInventoryFill();
		return;
	}
	const bool lootPending = m_inventoryFill[1].Busy();
	CTimer timer;
	timer.Start();
	// COP_ENGINE_PATCH: COP-ENG-256 - large batches, limited by actual work time.
	// Physical objects inside stacks must not impose a 32-items-per-frame delay.
	// Leave headroom for the rest of the UI frame. One indivisible resource load
	// can exceed this soft limit; never drain an unbounded list in one frame.
	bool batched[2] = {false, false};
	for (u32 work = 0; work < 4096 && timer.GetElapsed_sec() < 0.006f; ++work)
	{
		// Three loot quanta, then one actor quantum. An empty side yields its turn.
		u32 index = (m_inventoryFillTurn++ % 4) == 3 ? 0 : 1;
		if (!m_inventoryFill[index].Busy()) index = 1 - index;
		auto& queue = m_inventoryFill[index];
		if (!queue.Busy()) break;
		if (queue.Preparing())
		{
			queue.PrepareOne([this, index](u16 id, inventory_fill::Key& key)
			{
				PIItem item = ResolveInventoryFillItem(index, id);
				if (!item) return false;
				key = InventoryUtilities::InventorySortKey(item);
				key.last = index == 0 && PlaceLastInActorBag(item);
				return true;
			});
		}
		else
		{
			u16 id;
			bool last = false;
			if (!queue.Pop(id, &last)) continue;
			PIItem item = ResolveInventoryFillItem(index, id);
			if (!item) continue;
			CUIDragDropListEx* list = index == 0 ? m_pInventoryBagList : m_pDeadBodyBagList;
			if (!batched[index]) { list->BeginItemBatch(); batched[index] = true; }
			CUICellItem* cell = create_cell_item(item, true);
			if (last)
				list->SetItemAtEnd(cell);
			else
				list->SetItem(cell);
		}
	}
	if (batched[0]) m_pInventoryBagList->EndItemBatch();
	if (batched[1]) m_pDeadBodyBagList->EndItemBatch();
	UpdateInventoryFillButtons();
	if (lootPending && !m_inventoryFill[1].Busy()) UpdateDeadBodyBag();
}

bool CUIActorMenu::TryActiveSlot(CUICellItem* itm)
{
	PIItem	iitem	= (PIItem)itm->m_pData;
	u16 slot		= iitem->BaseSlot();

	if ( slot == GRENADE_SLOT )
	{
		PIItem	prev_iitem = m_pActorInvOwner->inventory().ItemFromSlot(slot);
		if ( prev_iitem && (prev_iitem->object().cNameSect() != iitem->object().cNameSect()) )
		{
			SendEvent_Item2Ruck( prev_iitem, m_pActorInvOwner->object_id() );
			SendEvent_Item2Slot( iitem, m_pActorInvOwner->object_id(), slot );
		}
		SendEvent_ActivateSlot( slot, m_pActorInvOwner->object_id() );
		return true;
	}
	if ( slot == DEVICE_SLOT )
	{

	}
	return false;
}

bool CUIActorMenu::ToSlotScript(CScriptGameObject* GO, bool force_place, u16 slot_id)
{
	CInventoryItem* iitem = GO->object().dcast_CObject()->cast_inventory_item();

	if (!iitem || !m_pActorInvOwner->inventory().InRuck(iitem))
		return false;

	CUIDragDropListEx* invlist = GetListByType(iActorBag);
	CUICellContainer* c = invlist->GetContainer();

	xrCriticalSectionGuard guard(c->csUi);
	CUIWindow::WINDOW_LIST& child_list = c->GetChildWndList();

	for (WINDOW_LIST_it it = child_list.begin(); child_list.end() != it; ++it)
	{
		CUICellItem* i = (CUICellItem*)(*it);
		PIItem	pitm = (PIItem)i->m_pData;
		if (pitm == iitem)
		{
			ToSlot(i, force_place, slot_id);
			return true;
		}
	}
	return false;
}

bool CUIActorMenu::ToSlot(CUICellItem* itm, bool force_place, u16 slot_id)
{
	CUIDragDropListEx*	old_owner			= itm->OwnerList();
	PIItem	iitem							= (PIItem)itm->m_pData;

	bool b_own_item							= (iitem->parent_id()==m_pActorInvOwner->object_id());
	if (slot_id==HELMET_SLOT)
	{
		CCustomOutfit* pOutfit = m_pActorInvOwner->GetOutfit();
		if(pOutfit && !pOutfit->bIsHelmetAvaliable)
			return false;
	}

	if (m_pActorInvOwner->inventory().CanPutInSlot(iitem, slot_id))
	{
		CUIDragDropListEx* new_owner = GetSlotList(slot_id);

		if ( slot_id == GRENADE_SLOT || !new_owner )
		{
			return true; //fake, sorry (((
		}
		if(slot_id==OUTFIT_SLOT)
		{
			CCustomOutfit* pOutfit = iitem->cast_outfit();
			if (pOutfit && !pOutfit->bIsHelmetAvaliable)
			{
				CUIDragDropListEx* helmet_list = GetSlotList(HELMET_SLOT);
				if (helmet_list->ItemsCount() == 1)
				{
					CUICellItem* helmet_cell = helmet_list->GetItemIdx(0);
					ToBag(helmet_cell, false);
				}
			}
		}


		bool result							= (!b_own_item) || m_pActorInvOwner->inventory().Slot(slot_id, iitem);
		VERIFY								(result);

		CUICellItem* i						= old_owner->RemoveItem(itm, (old_owner==new_owner) );

		new_owner->SetItem					(i);

		SendEvent_Item2Slot					(iitem, m_pActorInvOwner->object_id(), slot_id);

		SendEvent_ActivateSlot				(slot_id, m_pActorInvOwner->object_id());

		//ColorizeItem						( itm, false );
		if ( slot_id == OUTFIT_SLOT )
		{
			MoveArtefactsToBag();
		}
		return								true;
	}
	else
	{ // in case slot is busy
		if ( !force_place || slot_id == NO_ACTIVE_SLOT ) 
			return false;

		if ( m_pActorInvOwner->inventory().SlotIsPersistent(slot_id) && slot_id != DEVICE_SLOT  )
			return false;

		const static bool pistolsOnly = EngineExternal()[EEngineExternalGame::EnableInventoryPistolSlot];
		if ( slot_id == INV_SLOT_2 && m_pActorInvOwner->inventory().CanPutInSlot(iitem, INV_SLOT_3) && !pistolsOnly)
			return ToSlot(itm, force_place, INV_SLOT_3);

		if ( slot_id == INV_SLOT_3 && m_pActorInvOwner->inventory().CanPutInSlot(iitem, INV_SLOT_2) && !pistolsOnly)
			return ToSlot(itm, force_place, INV_SLOT_2);

		PIItem	_iitem						= m_pActorInvOwner->inventory().ItemFromSlot(slot_id);
		CUIDragDropListEx* slot_list		= GetSlotList(slot_id);
		VERIFY								(slot_list->ItemsCount()==1);

		CUICellItem* slot_cell				= slot_list->GetItemIdx(0);
		VERIFY								(slot_cell && ((PIItem)slot_cell->m_pData)==_iitem);

		bool result							= ToBag(slot_cell, false);
		VERIFY								(result);

		result								= ToSlot(itm, false, slot_id);

		if (b_own_item && result && slot_id == DEVICE_SLOT)
		{
			CCustomDevice* dev = iitem->cast_custom_device();
			dev->switch_device();
		}

		return result;
	}
}


bool CUIActorMenu::ToBag(CUICellItem* itm, bool b_use_cursor_pos)
{
	if (IsInventoryFillPending(itm->OwnerList())) return false; // COP-ENG-253
	// FFx0001
	if (!IsAllowTakeFromInvBox(itm)) {
		return false;
	}

	PIItem	iitem						= (PIItem)itm->m_pData;

	bool b_own_item						= (iitem->parent_id()==m_pActorInvOwner->object_id());

	bool b_already						= m_pActorInvOwner->inventory().InRuck(iitem);

	CUIDragDropListEx*	old_owner		= itm->OwnerList();
	CUIDragDropListEx*	new_owner		= nullptr;
	if(b_use_cursor_pos)
	{
			new_owner					= CUIDragDropListEx::m_drag_item->BackList();
			VERIFY						(GetListType(new_owner)==iActorBag);
	}else
			new_owner					= GetListByType(iActorBag);

	if(m_pActorInvOwner->inventory().CanPutInRuck(iitem) || (b_already && (new_owner!=old_owner)) )
	{
		// Pavel: если предмет в iActorTrade, то он уже должен находиться в рюкзаке
	    // Проверка нужна для того, чтобы не сбрасывалась граната в МП,
     	// при перекладывании из iActorTrade
		if (GetListType(old_owner) != iActorTrade)
		{
			bool result = b_already || (!b_own_item || m_pActorInvOwner->inventory().Ruck(iitem));
			R_ASSERT(result);
		}

		CUICellItem* i						= old_owner->RemoveItem(itm, (old_owner==new_owner) );
		if(!i)
			return false;

		if(b_use_cursor_pos)
			new_owner->SetItem				(i,old_owner->GetDragItemPosition());
		else
			new_owner->SetItem				(i);

		if(!b_already || !b_own_item)
			SendEvent_Item2Ruck					(iitem, m_pActorInvOwner->object_id());

		if ( m_currMenuMode == mmTrade && m_pPartnerInvOwner )
		{
			ColorizeItem( itm, !CanMoveToPartner( iitem ) );
		}
		return true;
	}
	return false;
}

bool CUIActorMenu::ToBeltScript(CScriptGameObject* GO, bool b_use_cursor_pos)
{
	CInventoryItem* iitem = GO->object().dcast_CObject()->cast_inventory_item();

	if (!iitem || !m_pActorInvOwner->inventory().InRuck(iitem))
		return false;

	CUIDragDropListEx* invlist = GetListByType(iActorBag);
	CUICellContainer* c = invlist->GetContainer();

	xrCriticalSectionGuard guard(c->csUi);
	CUIWindow::WINDOW_LIST& child_list = c->GetChildWndList();

	for (WINDOW_LIST_it it = child_list.begin(); child_list.end() != it; ++it)
	{
		CUICellItem* i = (CUICellItem*)(*it);
		PIItem	pitm = (PIItem)i->m_pData;
		if (pitm == iitem)
		{
			ToBelt(i, b_use_cursor_pos);
			return true;
		}
	}
	return false;
}

bool CUIActorMenu::ToBelt(CUICellItem* itm, bool b_use_cursor_pos)
{
	PIItem	iitem						= (PIItem)itm->m_pData;
	bool b_own_item						= (iitem->parent_id()==m_pActorInvOwner->object_id());

	if(m_pActorInvOwner->inventory().CanPutInBelt(iitem))
	{
		CUIDragDropListEx*	old_owner		= itm->OwnerList();
		CUIDragDropListEx*	new_owner		= nullptr;
		if(b_use_cursor_pos){
				new_owner					= CUIDragDropListEx::m_drag_item->BackList();
				VERIFY						(new_owner==m_pInventoryBeltList);
		}else
				new_owner					= m_pInventoryBeltList;

		bool result							= (!b_own_item) || m_pActorInvOwner->inventory().Belt(iitem);
		VERIFY								(result);
		CUICellItem* i						= old_owner->RemoveItem(itm, (old_owner==new_owner) );

		if(b_use_cursor_pos)
			new_owner->SetItem				(i,old_owner->GetDragItemPosition());
		else
			new_owner->SetItem				(i);

		if(!b_own_item)
			SendEvent_Item2Belt				(iitem, m_pActorInvOwner->object_id());

		//ColorizeItem						(itm, false);
		return								true;
	}
	else
	{ // in case belt slot is busy
		if(!iitem->Belt() || m_pActorInvOwner->inventory().BeltWidth()==0)
			return false;

		CUIDragDropListEx* belt_list		= nullptr;
		if(b_use_cursor_pos)
			belt_list						= CUIDragDropListEx::m_drag_item->BackList();
		else
			return false;

		Ivector2 belt_cell_pos				= belt_list->PickCell(GetUICursor().GetCursorPosition());
		if(belt_cell_pos.x==-1 && belt_cell_pos.y==-1)
			return false;

//		PIItem	_iitem						= m_pActorInvOwner->inventory().ItemFromSlot(slot_id);

		CUICellItem* slot_cell				= belt_list->GetCellAt(belt_cell_pos).m_item;
		if (!slot_cell)
			return false;

		bool result							= ToBag(slot_cell, false);
		VERIFY								(result);

		result								= ToBelt(itm, b_use_cursor_pos);
		return result;
	}
}

CUIDragDropListEx* CUIActorMenu::GetSlotList(u16 slot_idx)
{
	if (slot_idx == NO_ACTIVE_SLOT)
	{
		return nullptr;
	}

	if (slot_idx == GRENADE_SLOT)
	{
		//fake
		if (m_currMenuMode == mmTrade)
		{
			return m_pTradeActorBagList;
		}
		return m_pInventoryBagList;
	}

	if (slot_idx == GRENADE_SLOT)
	{
		//fake
		if (m_currMenuMode == mmTrade)
		{
			return m_pTradeActorBagList;
		}
		return m_pInventoryBagList;
	}

	if (m_pInvList[slot_idx])
		return m_pInvList[slot_idx];

	if (m_currMenuMode == mmTrade)
		return m_pTradeActorBagList;

	return m_pInventoryBagList;
}

bool CUIActorMenu::TryUseItem( CUICellItem* cell_itm )
{
	if ( !cell_itm )
	{
		return false;
	}
	PIItem item	= (PIItem)cell_itm->m_pData;

	CBottleItem*	pBottleItem		= smart_cast<CBottleItem*>	(item);
	CMedkit*		pMedkit			= smart_cast<CMedkit*>		(item);
	CAntirad*		pAntirad		= smart_cast<CAntirad*>		(item);
	CEatableItem*	pEatableItem	= smart_cast<CEatableItem*>	(item);

	if ( !(pMedkit || pAntirad || pEatableItem || pBottleItem) )
	{
		return false;
	}
	if ( !item->Useful() )
	{
		return false;
	}

	u16 recipient = m_pActorInvOwner->object_id();
	if ( item->parent_id() != recipient )
	{
		//move_item_from_to	(itm->parent_id(), recipient, itm->object_id());
		cell_itm->OwnerList()->RemoveItem( cell_itm, false );
	}

	SendEvent_Item_Eat		( item, recipient );
	PlaySnd					( eItemUse );
//	SetCurrentItem			( nullptr );
	return true;
}

bool CUIActorMenu::ToQuickSlot(CUICellItem* itm)
{
	PIItem iitem = (PIItem)itm->m_pData;
	CEatableItemObject* eat_item = smart_cast<CEatableItemObject*>(iitem);
	if(!eat_item)
		return false;

	//Alundaio: Prevent icons greater then 1x1 to be quick slotted
	Ivector2 iWH = iitem->GetInvGridRect().rb;
	if (iWH.x > 1 || iWH.y > 1)
		return false;
	//Alundaio: END

	u8 slot_idx = u8(m_pQuickSlot->PickCell(GetUICursor().GetCursorPosition()).x);
	if(slot_idx==255)
		return false;

	if (m_pQuickSlot && m_pQuickSlot->SetItem(create_cell_item(iitem), GetUICursor().GetCursorPosition())) {
		xr_strcpy(ACTOR_DEFS::g_quick_use_slots[slot_idx], iitem->m_section_id.c_str());
		return false;
	}

	return true;
}


bool CUIActorMenu::OnItemDropped(PIItem itm, CUIDragDropListEx* new_owner, CUIDragDropListEx* old_owner)
{
	CUICellItem*	_citem	= (new_owner->ItemsCount()==1) ? new_owner->GetItemIdx(0) : nullptr;
	PIItem _iitem	= _citem ? (PIItem)_citem->m_pData : nullptr;

	if(!_iitem)						return	false;
	if(!_iitem->CanAttach(itm))		return	false;

	if(old_owner != m_pInventoryBagList)	return	false;

	AttachAddon						(_iitem);

	return							true;
}

void CUIActorMenu::TryHidePropertiesBox()
{
	if ( m_UIPropertiesBox->IsShown() )
	{
		m_UIPropertiesBox->Hide();
	}
}

void CUIActorMenu::ActivatePropertiesBox()
{
	TryHidePropertiesBox();

	if(!(m_currMenuMode == mmInventory || m_currMenuMode == mmDeadBodySearch || m_currMenuMode == mmUpgrade || m_currMenuMode == mmTrade)) 
	{
		return;
	}

	PIItem item = CurrentIItem();
	if(!item) 
	{
		return;
	}

	CUICellItem* cell_item = CurrentItem();
	m_UIPropertiesBox->RemoveAll();
	bool b_show = false;

	if(m_currMenuMode == mmInventory || m_currMenuMode == mmDeadBodySearch) 
	{
		PropertiesBoxForSlots(item, b_show);
		PropertiesBoxForWeapon(cell_item, item, b_show);
		PropertiesBoxForAddon(item, b_show);
		PropertiesBoxForUsing(item, b_show);
		PropertiesBoxForPlaying(item, b_show);
		PropertiesBoxForParse(item, b_show);
		PropertiesBoxForDrop(cell_item, item, b_show);
	}
	else if(m_currMenuMode == mmUpgrade) 
	{
		PropertiesBoxForRepair(item, b_show);
	}
	//Alundaio: Ability to donate item to npc during trade
	else if (m_isDonateCurrentItem && m_currMenuMode == mmTrade)
	{
		CUIDragDropListEx* invlist = GetListByType(iActorBag);
		if (invlist->IsOwner(cell_item))
			PropertiesBoxForDonate(item, b_show);
	}
	//-Alundaio

	if(b_show) 
	{
		m_UIPropertiesBox->AutoUpdateSize();

		Fvector2 cursor_pos_;
		Frect vis_rect;
		GetAbsoluteRect(vis_rect);
		cursor_pos_ = GetUICursor().GetCursorPosition();
		cursor_pos_.sub(vis_rect.lt);
		m_UIPropertiesBox->Show(vis_rect, cursor_pos_);
		PlaySnd(eProperties);
	}
}

void CUIActorMenu::PropertiesBoxForSlots(PIItem item, bool& b_show)
{
	if (item->parent_id() != m_pActorInvOwner->object_id())
	{
		return;
	}

	CCustomOutfit* pOutfit = item->cast_outfit();
	CHelmet* pHelmet = item->cast_helmet();
	CBackpack* pBackpack = item->cast_backpack();
	CInventory& inv = m_pActorInvOwner->inventory();

	// Флаг-признак для невлючения пункта контекстного меню: Dreess Outfit, если костюм уже надет
	bool bAlreadyDressed = false;
	u16 cur_slot = item->BaseSlot();

	if (cur_slot == GRENADE_SLOT)
	{
		return;
	}

	if (!pOutfit && !pHelmet && !pBackpack && cur_slot != NO_ACTIVE_SLOT && !inv.SlotIsPersistent(cur_slot) && inv.CanPutInSlot(item, cur_slot))
	{
		m_UIPropertiesBox->AddItem("st_move_to_slot", nullptr, INVENTORY_TO_SLOT_ACTION);
		b_show = true;
	}
	if (item->Belt() && inv.CanPutInBelt(item))
	{
		m_UIPropertiesBox->AddItem("st_move_on_belt", nullptr, INVENTORY_TO_BELT_ACTION);
		b_show = true;
	}

	if (item->Ruck() && inv.CanPutInRuck(item) && (cur_slot == NO_ACTIVE_SLOT || !inv.SlotIsPersistent(cur_slot)))
	{
		if (!pOutfit)
		{
			if (!pHelmet)
			{
				if (!pBackpack)
				{
					m_UIPropertiesBox->AddItem("st_move_to_bag", nullptr, INVENTORY_TO_BAG_ACTION);
				}
				else
				{
					m_UIPropertiesBox->AddItem("st_undress_backpack", nullptr, INVENTORY_TO_BAG_ACTION);
				}
			}
			else
			{
				m_UIPropertiesBox->AddItem("st_undress_helmet", nullptr, INVENTORY_TO_BAG_ACTION);
			}
		}
		else
		{
			m_UIPropertiesBox->AddItem("st_undress_outfit", nullptr, INVENTORY_TO_BAG_ACTION);
		}

		bAlreadyDressed = true;
		b_show = true;
	}

	if (pOutfit && !bAlreadyDressed)
	{
		m_UIPropertiesBox->AddItem("st_dress_outfit", nullptr, INVENTORY_TO_SLOT_ACTION);
		b_show = true;
	}

	CCustomOutfit* outfit_in_slot = m_pActorInvOwner->GetOutfit();
	if (pHelmet && !bAlreadyDressed && (!outfit_in_slot || outfit_in_slot->bIsHelmetAvaliable))
	{
		m_UIPropertiesBox->AddItem("st_dress_helmet", nullptr, INVENTORY_TO_SLOT_ACTION);
		b_show = true;
	}

	if (pBackpack && !bAlreadyDressed)
	{
		m_UIPropertiesBox->AddItem("st_dress_backpack", nullptr, INVENTORY_TO_SLOT_ACTION);
		b_show = true;
	}
}

void CUIActorMenu::PropertiesBoxForWeapon( CUICellItem* cell_item, PIItem item, bool& b_show )
{
	//отсоединение аддонов от вещи
	CWeapon* pWeapon = item->cast_weapon();
	if (!pWeapon)
	{
		return;
	}

	if ( pWeapon->GrenadeLauncherAttachable() )
	{
		if ( pWeapon->IsGrenadeLauncherAttached() )
		{
			m_UIPropertiesBox->AddItem( "st_detach_gl",  nullptr, INVENTORY_DETACH_GRENADE_LAUNCHER_ADDON );
			b_show			= true;
		}
		else
		{
		}
	}
	if ( pWeapon->ScopeAttachable() )
	{
		if ( pWeapon->IsScopeAttached() )
		{
			m_UIPropertiesBox->AddItem( "st_detach_scope",  nullptr, INVENTORY_DETACH_SCOPE_ADDON );
			b_show			= true;
		}
		else
		{
		}
	}
	if ( pWeapon->SilencerAttachable() )
	{
		if ( pWeapon->IsSilencerAttached() )
		{
			m_UIPropertiesBox->AddItem( "st_detach_silencer",  nullptr, INVENTORY_DETACH_SILENCER_ADDON );
			b_show			= true;
		}
		else
		{
		}
	}
	if (pWeapon->cast_weapon_magazined() != nullptr && IsGameTypeSingleCompatible())
	{
		bool b = pWeapon->GetState() != CWeapon::EWeaponStates::eReload && (pWeapon->GetAmmoElapsed() || pWeapon->IsChamber() && pWeapon->GetAmmoChamberElapsed() && !pWeapon->IsGrenadeMode());
		if (!b)
		{
			for (u32 i = 0; i < cell_item->ChildsCount(); ++i)
			{
				CWeapon* pChildWpn = (CWeapon*)cell_item->Child(i)->m_pData;
				CWeaponMagazined* weap_mag = pChildWpn ? pChildWpn->cast_weapon_magazined() : nullptr;
				if (weap_mag != nullptr && weap_mag->GetState() != CWeapon::EWeaponStates::eReload && (weap_mag->GetAmmoElapsed() || weap_mag->IsChamber() && weap_mag->GetAmmoChamberElapsed() && !weap_mag->IsGrenadeMode()))
				{
					b = true;
					break; // for
				}
			}
		}
		if (b)
		{
			m_UIPropertiesBox->AddItem("st_unload_magazine", nullptr, INVENTORY_UNLOAD_MAGAZINE);
			b_show = true;
		}
	}
}
#include "../../xrEngine/string_table.h"
void CUIActorMenu::PropertiesBoxForAddon(PIItem item, bool& b_show)
{
	//присоединение аддонов к активному слоту (2 или 3)

	CScope* pScope = item->cast_addon_scope();
	CSilencer* pSilencer = item->cast_addon_silencer();
	CGrenadeLauncher* pGrenadeLauncher = item->cast_addon_grenade_launcher();
	CInventory& inv = m_pActorInvOwner->inventory();

	PIItem item_in_slot_2 = inv.ItemFromSlot(INV_SLOT_2);
	PIItem item_in_slot_3 = inv.ItemFromSlot(INV_SLOT_3);

	if (!item_in_slot_2 && !item_in_slot_3)
	{
		return;
	}

	if (pScope)
	{
		if (item_in_slot_2 && item_in_slot_2->CanAttach(pScope))
		{
			shared_str str = g_pStringTable->translate("st_attach_scope_to_pistol");
			str.printf("%s %s", str.c_str(), item_in_slot_2->m_name.c_str());
			m_UIPropertiesBox->AddItem(str.c_str(), (void*)item_in_slot_2, INVENTORY_ATTACH_ADDON);
			b_show = true;
		}
		if (item_in_slot_3 && item_in_slot_3->CanAttach(pScope))
		{
			shared_str str = EngineExternal()[EEngineExternalGame::EnableInventoryPistolSlot] ? g_pStringTable->translate("st_attach_scope_to_rifle") : g_pStringTable->translate("st_attach_scope_to_pistol");
			str.printf("%s %s", str.c_str(), item_in_slot_3->m_name.c_str());
			m_UIPropertiesBox->AddItem(str.c_str(), (void*)item_in_slot_3, INVENTORY_ATTACH_ADDON);
			b_show = true;
		}
		return;
	}

	if (pSilencer)
	{
		if (item_in_slot_2 && item_in_slot_2->CanAttach(pSilencer))
		{
			shared_str str = g_pStringTable->translate("st_attach_silencer_to_pistol");
			str.printf("%s %s", str.c_str(), item_in_slot_2->m_name.c_str());
			m_UIPropertiesBox->AddItem(str.c_str(), (void*)item_in_slot_2, INVENTORY_ATTACH_ADDON);
			b_show = true;
		}

		if (item_in_slot_3 && item_in_slot_3->CanAttach(pSilencer))
		{
			shared_str str = EngineExternal()[EEngineExternalGame::EnableInventoryPistolSlot] ? g_pStringTable->translate("st_attach_silencer_to_rifle") : g_pStringTable->translate("st_attach_silencer_to_pistol");
			str.printf("%s %s", str.c_str(), item_in_slot_3->m_name.c_str());
			m_UIPropertiesBox->AddItem(str.c_str(), (void*)item_in_slot_3, INVENTORY_ATTACH_ADDON);
			b_show = true;
		}
		return;
	}

	if (pGrenadeLauncher)
	{
		if (item_in_slot_2 && item_in_slot_2->CanAttach(pGrenadeLauncher))
		{
			shared_str str = g_pStringTable->translate("st_attach_gl_to_rifle");
			str.printf("%s %s", str.c_str(), item_in_slot_2->m_name.c_str());
			m_UIPropertiesBox->AddItem(str.c_str(), (void*)item_in_slot_2, INVENTORY_ATTACH_ADDON);
			b_show = true;
		}
		if (item_in_slot_3 && item_in_slot_3->CanAttach(pGrenadeLauncher))
		{
			shared_str str = g_pStringTable->translate("st_attach_gl_to_rifle");
			str.printf("%s %s", str.c_str(), item_in_slot_3->m_name.c_str());
			m_UIPropertiesBox->AddItem(str.c_str(), (void*)item_in_slot_3, INVENTORY_ATTACH_ADDON);
			b_show = true;
		}
	}
}

void CUIActorMenu::PropertiesBoxForUsing(PIItem item, bool& b_show)
{
	LPCSTR act_str = nullptr;
	CGameObject* GO = item->cast_game_object();
	shared_str section_name = GO->cNameSect();

	//ability to set eat string from settings
	act_str = READ_IF_EXISTS(pSettings, r_string, section_name, "default_use_text", 0);
	if (act_str)
	{
		m_UIPropertiesBox->AddItem(act_str, nullptr, INVENTORY_EAT_ACTION);
		b_show = true;
	}
	else {
		CMedkit*		pMedkit			= smart_cast<CMedkit*>		(item);
		CAntirad*		pAntirad		= smart_cast<CAntirad*>		(item);
		CEatableItem*	pEatableItem	= smart_cast<CEatableItem*>	(item);
		CBottleItem*	pBottleItem		= smart_cast<CBottleItem*>	(item);

		if ( pMedkit || pAntirad )
		{
			act_str = "st_use";
		}
		else if ( pBottleItem )
		{
			act_str = "st_drink";
		}
		else if ( pEatableItem )
		{
			act_str = *pEatableItem->UseText;
		}
		if ( act_str )
		{
			m_UIPropertiesBox->AddItem( act_str,  nullptr, INVENTORY_EAT_ACTION );
			b_show			= true;
		}
	}

	for (const CustomUseAction& action : custom_use_actions)
	{
		act_str = READ_IF_EXISTS(pSettings, r_string, section_name, action.text_key, nullptr);
		if (act_str)
		{
			m_UIPropertiesBox->AddItem(act_str, nullptr, action.tag);
			b_show = true;
		}
	}
}

void CUIActorMenu::PropertiesBoxForPlaying(PIItem item, bool& b_show)
{
	CPda* pPda = item->cast_pda();
	if(!pPda || !pPda->CanPlayScriptFunction())
		return;

	LPCSTR act_str = "st_play";
	m_UIPropertiesBox->AddItem(act_str,  nullptr, INVENTORY_PLAY_ACTION);
	b_show = true;
}

void CUIActorMenu::PropertiesBoxForDrop(CUICellItem* cell_item, PIItem item, bool& b_show)
{
	if(!item->IsQuestItem())
	{
		if(m_currMenuMode != mmDeadBodySearch) {
			m_UIPropertiesBox->AddItem("st_drop", nullptr, INVENTORY_DROP_ACTION);
			b_show = true;

			if(cell_item->ChildsCount()) {
				m_UIPropertiesBox->AddItem("st_drop_all", (void*)33, INVENTORY_DROP_ACTION);
			}
		}
		else {
			if(item->parent_id() == m_pActorInvOwner->object_id()) {
				m_UIPropertiesBox->AddItem("st_move_to", nullptr, INVENTORY_DROP_ACTION);
				b_show = true;

				if(cell_item->ChildsCount()) {
					m_UIPropertiesBox->AddItem("st_move_all", (void*)33, INVENTORY_DROP_ACTION);
				}
			}
		}
	}
	if(item->parent_id() != m_pActorInvOwner->object_id()) {
		m_UIPropertiesBox->AddItem("st_take_to", nullptr, INVENTORY_DROP_ACTION);
		b_show = true;

		if(cell_item->ChildsCount()) {
			m_UIPropertiesBox->AddItem("st_take_all", (void*)33, INVENTORY_DROP_ACTION);
		}
	}
}

void CUIActorMenu::PropertiesBoxForRepair(PIItem item, bool& b_show)
{
	CCustomOutfit* pOutfit = item->cast_outfit();
	CWeapon*       pWeapon = item->cast_weapon();
	CHelmet*       pHelmet = item->cast_helmet();

	if ( (pOutfit || pWeapon || pHelmet) && item->GetCondition() < 0.99f )
	{
		m_UIPropertiesBox->AddItem( "ui_inv_repair", nullptr, INVENTORY_REPAIR );
		b_show = true;
	}
}

//Alundaio: Ability to donate item during trade
void CUIActorMenu::PropertiesBoxForDonate(PIItem item, bool& b_show)
{
	m_UIPropertiesBox->AddItem("st_donate", NULL, INVENTORY_DONATE_ACTION);
	b_show = true;
}
//-Alundaio

void CUIActorMenu::PropertiesBoxForParse(PIItem item, bool& b_show)
{
	if (!item->m_parse_params.m_items.empty() && !item->m_parse_params.m_chances.empty())
	{
		m_UIPropertiesBox->AddItem("st_parse", nullptr, INVENTORY_PARSE_ITEM);
		b_show = true;
	}
}

void CUIActorMenu::ProcessPropertiesBoxClicked(CUIWindow* w, void* d)
{
	PIItem item	= CurrentIItem();
	CUICellItem* cell_item = CurrentItem();
	if (!m_UIPropertiesBox->GetClickedItem() || !item || !cell_item || !cell_item->OwnerList())
	{
		return;
	}
	CWeapon* weapon = item->cast_weapon();

	switch ( m_UIPropertiesBox->GetClickedItem()->GetTAG() )
	{
	case INVENTORY_TO_SLOT_ACTION:	ToSlot( cell_item, true, item->BaseSlot() );		break;
	case INVENTORY_TO_BELT_ACTION:	ToBelt( cell_item, false );		break;
	case INVENTORY_TO_BAG_ACTION:	ToBag ( cell_item, false );		break;
	case INVENTORY_DONATE_ACTION:
	{
		DonateCurrentItem(cell_item);
		break;
	}
	case INVENTORY_EAT_ACTION:
		TryUseItem( cell_item );
		break;	
	case INVENTORY_EAT2_ACTION:
	case INVENTORY_EAT3_ACTION:
	case INVENTORY_EAT4_ACTION:
	case INVENTORY_EAT5_ACTION:
	case INVENTORY_EAT6_ACTION:
	case INVENTORY_EAT7_ACTION:
	case INVENTORY_EAT8_ACTION:
	case INVENTORY_EAT9_ACTION:
	case INVENTORY_EAT10_ACTION:
	case INVENTORY_EAT11_ACTION:
	{
		const u32 tag = m_UIPropertiesBox->GetClickedItem()->GetTAG();
		const auto action = std::find_if(std::begin(custom_use_actions), std::end(custom_use_actions),
			[tag](const CustomUseAction& candidate) { return candidate.tag == tag; });
		CGameObject* GO = item->cast_game_object();
		LPCSTR functor_name = READ_IF_EXISTS(pSettings, r_string, GO->cNameSect(), action->functor_key, nullptr);
		if (functor_name)
		{
			luabind::functor<bool> functor;
			if (ai().script_engine().functor(functor_name, functor))
			{
				if (functor(GO->lua_game_object()))
					TryUseItem(cell_item);
			}
		}
		break;
	}
	case INVENTORY_DROP_ACTION:
		{
			void* d_ = m_UIPropertiesBox->GetClickedItem()->GetData();
			if(m_currMenuMode != mmDeadBodySearch) {
				if(d_ == (void*)33) {
					DropAllCurrentItem();
				}
				else {
					SendEvent_Item_Drop(item, m_pActorInvOwner->object_id());
				}
			}
			else {
				if(item->parent_id() == m_pActorInvOwner->object_id()) {
					if (CCar* car = m_pPartnerInvOwner ? m_pPartnerInvOwner->cast_car() : nullptr;
						car && car->HasTrunkWeightLimit())
					{
						// COP_ENGINE_PATCH: COP-ENG-084 - route the stack context action
						// through the same capacity-aware path as drag/drop and "put all".
						if(d_ == (void*)33) {
							u32 Iter = 0;
							while(Iter < cell_item->ChildsCount()) {
								CUICellItem* child_itm = cell_item->Child(Iter);
								if(!ToDeadBodyBag(child_itm, false)) {
									++Iter;
								}
							}
						}

						ToDeadBodyBag(cell_item, false);
					}
					else
					{
						auto ownerID = m_pPartnerInvOwner ? m_pPartnerInvOwner->object_id() : m_pInvBox->ID();
						bool isAllowPlace = IsAllowPlaceToInvBox(cell_item);

						if(d_ == (void*)33 && isAllowPlace) {
							for(u32 i = 0; i < cell_item->ChildsCount(); ++i) {
								CUICellItem* child_itm = cell_item->Child(i);
								PIItem child_iitm = (PIItem)(child_itm->m_pData);

								move_item_from_to(item->parent_id(), ownerID, child_iitm->object_id());
							}
						}

						if (isAllowPlace) {
							move_item_from_to(item->parent_id(), ownerID, item->object_id());
						}
					}
				}
				else {
					auto ownerID = m_pPartnerInvOwner ? m_pPartnerInvOwner->object_id() : m_pInvBox->ID();

					if(d_ == (void*)33) {
						u32 Iter = 0;
						while(Iter < cell_item->ChildsCount()) {
							CUICellItem* child_itm = cell_item->Child(Iter);
							if(!ToBag(child_itm, false)) {
								++Iter;
							}
						}
					}

					ToBag(cell_item, false);
				}
			}
			break;
		}
	case INVENTORY_ATTACH_ADDON:
		{
			PIItem item_ = CurrentIItem(); // temporary storing because of AttachAddon is setting curiitem to nullptr
			AttachAddon((PIItem)(m_UIPropertiesBox->GetClickedItem()->GetData()));
			if(m_currMenuMode==mmDeadBodySearch)
				RemoveItemFromList(m_pDeadBodyBagList, item_);
			
			break;
		}
	case INVENTORY_DETACH_SCOPE_ADDON:
		if ( weapon )
		{
			DetachAddon( weapon->GetScopeName().c_str() );
			for ( u32 i = 0; i < cell_item->ChildsCount(); ++i )
			{
				CUICellItem* child_itm = cell_item->Child(i);
				PIItem child_iitm = (PIItem)(child_itm->m_pData);
				CWeapon* wpn = child_iitm ? child_iitm->cast_weapon() : nullptr;
				if (child_iitm && wpn)
				{
					DetachAddon(wpn->GetScopeName().c_str(), child_iitm);
				}
			}
		}
		break;
	case INVENTORY_DETACH_SILENCER_ADDON:
		if ( weapon )
		{
			DetachAddon( weapon->GetSilencerName().c_str() );
			for ( u32 i = 0; i < cell_item->ChildsCount(); ++i )
			{
				CUICellItem* child_itm = cell_item->Child(i);
				PIItem child_iitm = (PIItem)(child_itm->m_pData);
				CWeapon* wpn = child_iitm ? child_iitm->cast_weapon() : nullptr;
				if (child_iitm && wpn)
				{
					DetachAddon(wpn->GetSilencerName().c_str(), child_iitm);
				}
			}
		}
		break;
	case INVENTORY_DETACH_GRENADE_LAUNCHER_ADDON:
		if ( weapon )
		{
			DetachAddon( weapon->GetGrenadeLauncherName().c_str() );
			for ( u32 i = 0; i < cell_item->ChildsCount(); ++i )
			{
				CUICellItem* child_itm = cell_item->Child(i);
				PIItem child_iitm = (PIItem)(child_itm->m_pData);
				CWeapon* wpn = child_iitm ? child_iitm->cast_weapon() : nullptr;
				if (child_iitm && wpn)
				{
					DetachAddon(wpn->GetGrenadeLauncherName().c_str(), child_iitm);
				}
			}
		}
		break;
	case INVENTORY_RELOAD_MAGAZINE:
		if ( weapon )
		{
			weapon->Action( kWPN_RELOAD, CMD_START );
		}
		break;
	case INVENTORY_UNLOAD_MAGAZINE:
		{
			CWeapon* weapon = (CWeapon*)cell_item->m_pData;
			CWeaponMagazined* weap_mag = weapon ? weapon->cast_weapon_magazined() : nullptr;
			if (weap_mag == nullptr)
			{
				break;
			}

			UnloadWeapon(weap_mag);
			if (!weap_mag->IsGrenadeMode())
			{
				weap_mag->UnloadChamber();
			}
			for (u32 i = 0; i < cell_item->ChildsCount(); ++i)
			{
				CUICellItem* child_itm = cell_item->Child(i);
				weapon = (CWeapon*)child_itm->m_pData;
				CWeaponMagazined* child_weap_mag = weapon ? weapon->cast_weapon_magazined() : nullptr;
				if (child_weap_mag != nullptr)
				{
					UnloadWeapon(child_weap_mag);
					if (!child_weap_mag->IsGrenadeMode())
					{
						child_weap_mag->UnloadChamber();
					}
				}
			}
			break;
		}
	case INVENTORY_REPAIR:
		{
			TryRepairItem(this,0);
			return;
			break;
		}
	case INVENTORY_PLAY_ACTION:
		{
			if (CPda* pPda = item->cast_pda())
			{
				pPda->PlayScriptFunction();
			}
			break;
		}
	case INVENTORY_PARSE_ITEM:
	{
		auto tpGame = smart_cast<game_sv_Single*>(Level().Server->game);
		if (tpGame == nullptr) {
			break;
		}

		CActor* actor = Level().CurrentEntity() ? Level().CurrentEntity()->cast_actor() : nullptr;
		if (actor == nullptr) {
			break;
		}

		extern CSE_Abstract* CALifeSimulator__spawn_item2(CALifeSimulator* self_, LPCSTR section, const Fvector& position, u32 level_vertex_id, GameGraph::_GRAPH_ID game_vertex_id, ALife::_OBJECT_ID id_parent);

		int Count = item->m_parse_params.m_items.size();
		int Count2 = item->m_parse_params.m_chances.size();

		for (int i = 0; i < Count; ++i)
		{
			float chance = 0.0f;

			if (i >= Count2)
			{
				chance = item->m_parse_params.m_chances.back();
			}
			else
			{
				chance = item->m_parse_params.m_chances[i];
			}

			if (chance >= ::Random.randF(0.0f, 1.0f))
			{
				CALifeSimulator__spawn_item2(&tpGame->alife(), *item->m_parse_params.m_items[i], actor->Position(), actor->ai_location().level_vertex_id(), actor->ai_location().game_vertex_id(), actor->ID());
			}
		}
		item->object().DestroyObject();
	}break;
	}//switch

//	SetCurrentItem( nullptr );
	UpdateItemsPlace();
	UpdateConditionProgressBars();
}//ProcessPropertiesBoxClicked

void CUIActorMenu::UpdateOutfit()
{
	for ( u8 i = 0; i < m_ArtefactSlotsCount; ++i )
	{
		m_belt_list_over[i]->SetVisible( true );
	}

	u32 af_count = m_pActorInvOwner->inventory().BeltWidth();
	//VERIFY( 0 <= af_count && af_count <= 5 );

	VERIFY( m_pInventoryBeltList );
	CCustomOutfit* outfit    = m_pActorInvOwner->GetOutfit();
	if(outfit && !outfit->bIsHelmetAvaliable && m_HelmetOver)
		m_HelmetOver->Show(true);
	else if (m_HelmetOver)
		m_HelmetOver->Show(false);

	if ( !outfit )
	{
		MoveArtefactsToBag();
		return;
	}

	Ivector2 afc;
	afc.x = m_pInventoryBeltList->CellsCapacity().x;
	afc.y = m_pInventoryBeltList->CellsCapacity().y;

	m_pInventoryBeltList->SetCellsCapacity( afc );

	for ( u8 i = 0; i < af_count; ++i )
	{
		m_belt_list_over[i]->SetVisible( false );
	}
}

void CUIActorMenu::MoveArtefactsToBag()
{
	while ( m_pInventoryBeltList->ItemsCount() )
	{
		CUICellItem* ci = m_pInventoryBeltList->GetItemIdx(0);
		VERIFY( ci && ci->m_pData );
		ToBag( ci, false );
	}//for i
	m_pInventoryBeltList->ClearAll( true );
}

void CUIActorMenu::RefreshCurrentItemCell()
{
	CUICellItem* ci = CurrentItem();
	if (!ci)
		return;

	if (ci->ChildsCount() > 0)
	{
		CUIDragDropListEx* invlist = GetListByType(iActorBag);

		if (invlist->IsOwner(ci))
		{
			CUICellItem* parent = invlist->RemoveItem(ci, true);

			while (parent->ChildsCount())
			{
				CUICellItem* child = parent->PopChild(NULL);
				invlist->SetItem(child);
			}

			invlist->SetItem(parent, GetUICursor().GetCursorPosition());
		}
	}
}
